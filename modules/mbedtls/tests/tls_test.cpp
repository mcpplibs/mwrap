// TLS through the modules: an EC P-256 key generated, a self-signed certificate written for it
// and read back, then a client and a server shaking hands over two in-memory pipes (TLS 1.3, the
// client verifying the certificate and the host name), a message each way, and a client that
// trusts another certificate refused.
import std;
import mcpplibs.mwrap.mbedtls;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace ssl_macros = mcpplibs::mwrap::mbedtls::ssl::macros;
namespace x509_macros = mcpplibs::mwrap::mbedtls::x509_crt::macros;

namespace {

struct Random {
    mbedtls_entropy_context entropy{};
    mbedtls_ctr_drbg_context generator{};
    Random()
    {
        mbedtls_entropy_init(&entropy);
        mbedtls_ctr_drbg_init(&generator);
        const std::string_view personal = "mwrap-tls-test";
        mbedtls_ctr_drbg_seed(&generator, mbedtls_entropy_func, &entropy,
                              reinterpret_cast<const unsigned char*>(personal.data()), personal.size());
    }
    ~Random()
    {
        mbedtls_ctr_drbg_free(&generator);
        mbedtls_entropy_free(&entropy);
    }
};

// A key and a certificate for `name`, signed by the key itself, as PEM.
struct Identity {
    mbedtls_pk_context key{};
    std::string certificate;
    Identity(Random& random, const char* name)
    {
        mbedtls_pk_init(&key);
        mbedtls_pk_setup(&key, mbedtls_pk_info_from_type(MBEDTLS_PK_ECKEY));
        mbedtls_ecp_gen_key(MBEDTLS_ECP_DP_SECP256R1, mcpplibs::mwrap::mbedtls::mbedtls_pk_ec(key), mbedtls_ctr_drbg_random,
                            &random.generator);
        mbedtls_x509write_cert writer;
        mbedtls_x509write_crt_init(&writer);
        mbedtls_x509write_crt_set_version(&writer, x509_macros::MBEDTLS_X509_CRT_VERSION_3);
        mbedtls_x509write_crt_set_md_alg(&writer, MBEDTLS_MD_SHA256);
        mbedtls_x509write_crt_set_subject_key(&writer, &key);
        mbedtls_x509write_crt_set_issuer_key(&writer, &key);
        const std::string subject = std::string("CN=") + name;
        mbedtls_x509write_crt_set_subject_name(&writer, subject.c_str());
        mbedtls_x509write_crt_set_issuer_name(&writer, subject.c_str());
        unsigned char serial[] = {0x01};
        mbedtls_x509write_crt_set_serial_raw(&writer, serial, sizeof serial);
        mbedtls_x509write_crt_set_validity(&writer, "20250101000000", "20450101000000");
        mbedtls_x509write_crt_set_basic_constraints(&writer, 1, 0);
        std::array<unsigned char, 4096> pem{};
        if (mbedtls_x509write_crt_pem(&writer, pem.data(), pem.size(), mbedtls_ctr_drbg_random,
                                      &random.generator) == 0)
            certificate = reinterpret_cast<const char*>(pem.data());
        mbedtls_x509write_crt_free(&writer);
    }
    ~Identity() { mbedtls_pk_free(&key); }
};

// One direction of the connection.
struct Pipe {
    std::string bytes;
};

struct Ends {
    Pipe* out;
    Pipe* in;
};

int send_to(void* context, const unsigned char* data, std::size_t length)
{
    static_cast<Ends*>(context)->out->bytes.append(reinterpret_cast<const char*>(data), length);
    return static_cast<int>(length);
}

int receive_from(void* context, unsigned char* data, std::size_t length)
{
    auto& in = static_cast<Ends*>(context)->in->bytes;
    if (in.empty()) return ssl_macros::MBEDTLS_ERR_SSL_WANT_READ;
    const std::size_t count = std::min(length, in.size());
    std::memcpy(data, in.data(), count);
    in.erase(0, count);
    return static_cast<int>(count);
}

struct Side {
    mbedtls_ssl_config config{};
    mbedtls_ssl_context context{};
    Side() { mbedtls_ssl_config_init(&config); mbedtls_ssl_init(&context); }
    ~Side() { mbedtls_ssl_free(&context); mbedtls_ssl_config_free(&config); }
};

// The two handshakes driven in turn until both end; each one's last result.
std::pair<int, int> shake(Side& client, Side& server)
{
    int from_client = ssl_macros::MBEDTLS_ERR_SSL_WANT_READ, from_server = from_client;
    for (int round = 0; round < 64 && (from_client != 0 || from_server != 0); ++round) {
        if (from_client != 0) from_client = mbedtls_ssl_handshake(&client.context);
        if (from_server != 0) from_server = mbedtls_ssl_handshake(&server.context);
        const bool waiting = from_client == ssl_macros::MBEDTLS_ERR_SSL_WANT_READ ||
                             from_server == ssl_macros::MBEDTLS_ERR_SSL_WANT_READ || from_client == 0 ||
                             from_server == 0;
        if (!waiting) break;
    }
    return {from_client, from_server};
}

std::string read_all(Side& side)
{
    std::array<unsigned char, 256> buffer{};
    for (int tries = 0; tries < 8; ++tries) {
        const int got = mbedtls_ssl_read(&side.context, buffer.data(), buffer.size());
        if (got > 0) return std::string(reinterpret_cast<const char*>(buffer.data()), static_cast<std::size_t>(got));
        if (got != ssl_macros::MBEDTLS_ERR_SSL_RECEIVED_NEW_SESSION_TICKET) return std::format("<{}>", got);
    }
    return "<no data>";
}

} // namespace

static UTest tls{"mbedtls.tls", [] {
    "a self-signed certificate written, read back, and a TLS 1.3 handshake over memory"_test = [] {
        expect(psa_crypto_init() == 0);
        Random random;
        Identity server_identity(random, "localhost");
        expect(server_identity.certificate.starts_with("-----BEGIN CERTIFICATE-----"));
        mbedtls_x509_crt trusted;
        mbedtls_x509_crt_init(&trusted);
        const int parsed = mbedtls_x509_crt_parse(
            &trusted, reinterpret_cast<const unsigned char*>(server_identity.certificate.c_str()),
            server_identity.certificate.size() + 1);
        expect(parsed == 0) << std::format("parse {}", parsed);

        Pipe to_server, to_client;
        Ends client_ends{&to_server, &to_client}, server_ends{&to_client, &to_server};
        Side client, server;
        mbedtls_ssl_config_defaults(&server.config, ssl_macros::MBEDTLS_SSL_IS_SERVER,
                                    ssl_macros::MBEDTLS_SSL_TRANSPORT_STREAM, ssl_macros::MBEDTLS_SSL_PRESET_DEFAULT);
        mbedtls_ssl_conf_rng(&server.config, mbedtls_ctr_drbg_random, &random.generator);
        expect(mbedtls_ssl_conf_own_cert(&server.config, &trusted, &server_identity.key) == 0);
        mbedtls_ssl_config_defaults(&client.config, ssl_macros::MBEDTLS_SSL_IS_CLIENT,
                                    ssl_macros::MBEDTLS_SSL_TRANSPORT_STREAM, ssl_macros::MBEDTLS_SSL_PRESET_DEFAULT);
        mbedtls_ssl_conf_rng(&client.config, mbedtls_ctr_drbg_random, &random.generator);
        mbedtls_ssl_conf_authmode(&client.config, ssl_macros::MBEDTLS_SSL_VERIFY_REQUIRED);
        mbedtls_ssl_conf_ca_chain(&client.config, &trusted, nullptr);
        expect(mbedtls_ssl_setup(&server.context, &server.config) == 0 &&
               mbedtls_ssl_setup(&client.context, &client.config) == 0);
        mbedtls_ssl_set_hostname(&client.context, "localhost");
        mbedtls_ssl_set_bio(&client.context, &client_ends, send_to, receive_from, nullptr);
        mbedtls_ssl_set_bio(&server.context, &server_ends, send_to, receive_from, nullptr);
        const auto [client_result, server_result] = shake(client, server);
        expect(client_result == 0 && server_result == 0)
            << std::format("handshake {} {}", client_result, server_result);
        expect(std::string_view(mbedtls_ssl_get_version(&client.context)) == "TLSv1.3");
        const std::string_view hello = "hello", world = "world";
        expect(mbedtls_ssl_write(&client.context, reinterpret_cast<const unsigned char*>(hello.data()),
                                 hello.size()) == static_cast<int>(hello.size()));
        expect(read_all(server) == hello);
        expect(mbedtls_ssl_write(&server.context, reinterpret_cast<const unsigned char*>(world.data()),
                                 world.size()) == static_cast<int>(world.size()));
        expect(read_all(client) == world);
        mbedtls_x509_crt_free(&trusted);
    };

    "a client that trusts another certificate refuses the server's"_test = [] {
        expect(psa_crypto_init() == 0);
        Random random;
        Identity server_identity(random, "localhost"), stranger(random, "localhost");
        mbedtls_x509_crt own, other;
        mbedtls_x509_crt_init(&own);
        mbedtls_x509_crt_init(&other);
        mbedtls_x509_crt_parse(&own, reinterpret_cast<const unsigned char*>(server_identity.certificate.c_str()),
                               server_identity.certificate.size() + 1);
        mbedtls_x509_crt_parse(&other, reinterpret_cast<const unsigned char*>(stranger.certificate.c_str()),
                               stranger.certificate.size() + 1);
        Pipe to_server, to_client;
        Ends client_ends{&to_server, &to_client}, server_ends{&to_client, &to_server};
        Side client, server;
        mbedtls_ssl_config_defaults(&server.config, ssl_macros::MBEDTLS_SSL_IS_SERVER,
                                    ssl_macros::MBEDTLS_SSL_TRANSPORT_STREAM, ssl_macros::MBEDTLS_SSL_PRESET_DEFAULT);
        mbedtls_ssl_conf_rng(&server.config, mbedtls_ctr_drbg_random, &random.generator);
        mbedtls_ssl_conf_own_cert(&server.config, &own, &server_identity.key);
        mbedtls_ssl_config_defaults(&client.config, ssl_macros::MBEDTLS_SSL_IS_CLIENT,
                                    ssl_macros::MBEDTLS_SSL_TRANSPORT_STREAM, ssl_macros::MBEDTLS_SSL_PRESET_DEFAULT);
        mbedtls_ssl_conf_rng(&client.config, mbedtls_ctr_drbg_random, &random.generator);
        mbedtls_ssl_conf_authmode(&client.config, ssl_macros::MBEDTLS_SSL_VERIFY_REQUIRED);
        mbedtls_ssl_conf_ca_chain(&client.config, &other, nullptr);
        mbedtls_ssl_setup(&server.context, &server.config);
        mbedtls_ssl_setup(&client.context, &client.config);
        mbedtls_ssl_set_hostname(&client.context, "localhost");
        mbedtls_ssl_set_bio(&client.context, &client_ends, send_to, receive_from, nullptr);
        mbedtls_ssl_set_bio(&server.context, &server_ends, send_to, receive_from, nullptr);
        const auto [client_result, server_result] = shake(client, server);
        expect(client_result == x509_macros::MBEDTLS_ERR_X509_CERT_VERIFY_FAILED)
            << std::format("client {}", client_result);
        expect((mbedtls_ssl_get_verify_result(&client.context) & x509_macros::MBEDTLS_X509_BADCERT_NOT_TRUSTED) != 0);
        mbedtls_x509_crt_free(&own);
        mbedtls_x509_crt_free(&other);
    };
}};

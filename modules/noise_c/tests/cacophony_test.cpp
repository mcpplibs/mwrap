// Noise-C through the module, held to cacophony's vectors (data/cacophony.json: 240 handshakes of the fifteen
// fundamental patterns, both curves, both ciphers, four hashes): every handshake message, the handshake hash and the
// transport messages after the split equal the vector's bytes, and each side reads what the other wrote (the eight XX
// vectors also compiled in, for a target with no host file system). And a Noise XX
// handshake between fresh keys, its transport both ways, a changed byte refused.
import std;
import mcpplibs.mwrap.noise_c;
import mcpplibs.mwrap.cjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::noise_c::macros;

namespace {

std::filesystem::path data_dir() {
    return std::filesystem::path(std::source_location::current().file_name()).parent_path() / "data";
}

std::vector<std::uint8_t> bytes_of(const cJSON* item) {
    std::vector<std::uint8_t> out;
    if (item == nullptr || cJSON_IsString(item) == 0) return out;
    const std::string_view hex = cJSON_GetStringValue(item);
    for (std::size_t at = 0; at + 1 < hex.size(); at += 2)
        out.push_back(static_cast<std::uint8_t>(std::stoi(std::string(hex.substr(at, 2)), nullptr, 16)));
    return out;
}

// Runs one vector; empty when every byte agrees, else what differed.
std::string run(const cJSON* vector) {
    const std::string name = cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(vector, "protocol_name"));
    const auto field = [&](const char* key) { return bytes_of(cJSON_GetObjectItemCaseSensitive(vector, key)); };
    const std::string pattern = name.substr(6, name.find('_', 6) - 6);
    const bool one_way = pattern.size() == 1;
    NoiseHandshakeState* initiator = nullptr;
    NoiseHandshakeState* responder = nullptr;
    if (noise_handshakestate_new_by_name(&initiator, name.c_str(), NOISE_ROLE_INITIATOR) != NOISE_ERROR_NONE ||
        noise_handshakestate_new_by_name(&responder, name.c_str(), NOISE_ROLE_RESPONDER) != NOISE_ERROR_NONE)
        return name + ": not a protocol Noise-C knows";
    const auto set_private = [](NoiseDHState* dh, const std::vector<std::uint8_t>& key) {
        return key.empty() || noise_dhstate_set_keypair_private(dh, key.data(), key.size()) == NOISE_ERROR_NONE;
    };
    const auto set_public = [](NoiseDHState* dh, const std::vector<std::uint8_t>& key) {
        return key.empty() || noise_dhstate_set_public_key(dh, key.data(), key.size()) == NOISE_ERROR_NONE;
    };
    bool keys = set_private(noise_handshakestate_get_local_keypair_dh(initiator), field("init_static")) &&
                set_public(noise_handshakestate_get_remote_public_key_dh(initiator), field("init_remote_static")) &&
                set_private(noise_handshakestate_get_local_keypair_dh(responder), field("resp_static")) &&
                set_public(noise_handshakestate_get_remote_public_key_dh(responder), field("resp_remote_static")) &&
                set_private(noise_handshakestate_get_fixed_ephemeral_dh(initiator), field("init_ephemeral"));
    // A one-way pattern's responder has no ephemeral key (the vectors carry one anyway).
    if (!one_way) keys = keys && set_private(noise_handshakestate_get_fixed_ephemeral_dh(responder), field("resp_ephemeral"));
    for (auto [side, key] : {std::pair{initiator, "init_prologue"}, std::pair{responder, "resp_prologue"}}) {
        const auto prologue = field(key);
        if (!prologue.empty()) keys = keys && noise_handshakestate_set_prologue(side, prologue.data(), prologue.size()) == NOISE_ERROR_NONE;
    }
    std::string said;
    if (!keys || noise_handshakestate_start(initiator) != NOISE_ERROR_NONE || noise_handshakestate_start(responder) != NOISE_ERROR_NONE)
        said = name + ": the keys or the start refused";
    const cJSON* messages = cJSON_GetObjectItemCaseSensitive(vector, "messages");
    const int count = cJSON_GetArraySize(messages);
    std::array<std::uint8_t, 4096> message{}, payload{};
    int index = 0;
    bool initiator_sends = true;
    for (; said.empty() && index < count; ++index) {
        if (noise_handshakestate_get_action(initiator) == NOISE_ACTION_SPLIT &&
            noise_handshakestate_get_action(responder) == NOISE_ACTION_SPLIT)
            break;
        NoiseHandshakeState* send = initiator_sends ? initiator : responder;
        NoiseHandshakeState* receive = initiator_sends ? responder : initiator;
        if (!one_way) initiator_sends = !initiator_sends;
        auto text = bytes_of(cJSON_GetObjectItemCaseSensitive(cJSON_GetArrayItem(messages, index), "payload"));
        const auto want = bytes_of(cJSON_GetObjectItemCaseSensitive(cJSON_GetArrayItem(messages, index), "ciphertext"));
        NoiseBuffer out{}, in{};
        noise_buffer_set_output(out, message.data(), message.size());
        noise_buffer_set_input(in, text.data(), text.size());
        if (noise_handshakestate_write_message(send, &out, &in) != NOISE_ERROR_NONE ||
            !std::ranges::equal(std::span(out.data, out.size), want))
            said = std::format("{}: handshake message {} differs", name, index);
        noise_buffer_set_output(in, payload.data(), payload.size());
        if (said.empty() && (noise_handshakestate_read_message(receive, &out, &in) != NOISE_ERROR_NONE ||
                             !std::ranges::equal(std::span(in.data, in.size), text)))
            said = std::format("{}: handshake message {} not read back", name, index);
    }
    if (const auto hash = field("handshake_hash"); said.empty() && !hash.empty()) {
        std::vector<std::uint8_t> got(hash.size());
        for (NoiseHandshakeState* side : {initiator, responder})
            if (noise_handshakestate_get_handshake_hash(side, got.data(), got.size()) != NOISE_ERROR_NONE || got != hash)
                said = name + ": the handshake hash differs";
    }
    NoiseCipherState *initiator_send = nullptr, *initiator_receive = nullptr, *responder_send = nullptr, *responder_receive = nullptr;
    if (said.empty() && (noise_handshakestate_split(initiator, &initiator_send, &initiator_receive) != NOISE_ERROR_NONE ||
                         noise_handshakestate_split(responder, &responder_send, &responder_receive) != NOISE_ERROR_NONE))
        said = name + ": the split refused";
    for (; said.empty() && index < count; ++index) {
        NoiseCipherState* send = initiator_sends ? initiator_send : responder_send;
        NoiseCipherState* receive = initiator_sends ? responder_receive : initiator_receive;
        if (!one_way) initiator_sends = !initiator_sends;
        const auto text = bytes_of(cJSON_GetObjectItemCaseSensitive(cJSON_GetArrayItem(messages, index), "payload"));
        const auto want = bytes_of(cJSON_GetObjectItemCaseSensitive(cJSON_GetArrayItem(messages, index), "ciphertext"));
        std::ranges::copy(text, message.begin());
        NoiseBuffer buffer{};
        noise_buffer_set_inout(buffer, message.data(), text.size(), message.size());
        if (noise_cipherstate_encrypt(send, &buffer) != NOISE_ERROR_NONE || !std::ranges::equal(std::span(buffer.data, buffer.size), want))
            said = std::format("{}: transport message {} differs", name, index);
        else if (noise_cipherstate_decrypt(receive, &buffer) != NOISE_ERROR_NONE || !std::ranges::equal(std::span(buffer.data, buffer.size), text))
            said = std::format("{}: transport message {} not read back", name, index);
    }
    for (NoiseCipherState* state : {initiator_send, initiator_receive, responder_send, responder_receive})
        if (state != nullptr) noise_cipherstate_free(state);
    noise_handshakestate_free(initiator);
    noise_handshakestate_free(responder);
    return said;
}

// The eight Noise_XX_25519 vectors of data/cacophony.json, its lines unchanged, here so that a target with no host file
// system (the Web, under node) runs them too.
constexpr std::string_view xx_vectors = R"json({"vectors": [
{"protocol_name": "Noise_XX_25519_AESGCM_BLAKE2b", "init_prologue": "4a6f686e2047616c74", "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1", "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a", "resp_prologue": "4a6f686e2047616c74", "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893", "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b", "handshake_hash": "93bc73059d78d6409b76bc43e76ec5b3a6a3612d5a94c1c8f81308d06a8a049511f717a87d4d8b4abe0f12ac73d7a9047d0d4fcac80456fbff1349655c454046", "messages": [{"payload": "4c756477696720766f6e204d69736573", "ciphertext": "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79444c756477696720766f6e204d69736573"}, {"payload": "4d757272617920526f746862617264", "ciphertext": "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f144808843cf031a86733a890297fda30d4b471d0ceeff97124c67a7b656356862398ad52e08b423271d80894ace0fc531c39492823f2cc8f5ebe97a7feffaae500aef491ef9815e8e024ac906b3678983549ec8"}, {"payload": "462e20412e20486179656b", "ciphertext": "ee1c5e4fe3060d7014884f9328573c4f2e3c5593c3ef574b418e8bb397792a77db4cc497ce5db0c79d29afbbb78a3059d289413105384ef2738071c015c39467f6e9b61eb3e2f1db47d5f6"}, {"payload": "4361726c204d656e676572", "ciphertext": "7ab9b6ee246550448f838ec94ab1c3cb93e7d475dc8aa7434e6462"}, {"payload": "4a65616e2d426170746973746520536179", "ciphertext": "3d741aa91dff33adf4758746ddbf2b6afef8b64768b1d589e6bd999f7e7c7e4287"}, {"payload": "457567656e2042f6686d20766f6e2042617765726b", "ciphertext": "6645a432705ba19de0dedaf6c9f2c4ecfa2447d48eac868bffd3ae8d899d6656a0a00c5699"}]},
{"protocol_name": "Noise_XX_25519_AESGCM_BLAKE2s", "init_prologue": "4a6f686e2047616c74", "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1", "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a", "resp_prologue": "4a6f686e2047616c74", "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893", "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b", "handshake_hash": "90beb3518585efdb9c4d038507792f57d99e1ec020871cc5ee8fb8ec015a2166", "messages": [{"payload": "4c756477696720766f6e204d69736573", "ciphertext": "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79444c756477696720766f6e204d69736573"}, {"payload": "4d757272617920526f746862617264", "ciphertext": "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f144808843634564bd977239d69da02ca48e74df0b51163816ee3a23b2b5c18f070438f510ddb0d8029e11bff2822f24d428d360fb854e385a4bd05b23ffd951e20662611b4351c0d3a6554bb15c8eb19a36347d"}, {"payload": "462e20412e20486179656b", "ciphertext": "0bdb0a4fbb0c13bbc9974900c401a9e84078cf813ef0159ceea5eca94fca40f43b5093c7f6afb2f44990cb43dd8832959deab76fbc9c70756b3efc216b345d8d734e16624e2d9b8b28c1a2"}, {"payload": "4361726c204d656e676572", "ciphertext": "bda60d063b3fdd955d4d8eb1d1d0f2c7f446d29c95f303724a9d99"}, {"payload": "4a65616e2d426170746973746520536179", "ciphertext": "18bcd3467fe240f01369d9738b2ab0aa8744ec9787e5838019833e04095bd5e964"}, {"payload": "457567656e2042f6686d20766f6e2042617765726b", "ciphertext": "d150aa092584136a9ddd3ee7573ab9e2d39ee6d817306fdcaffd4f4af41bedc2f767530688"}]},
{"protocol_name": "Noise_XX_25519_AESGCM_SHA256", "init_prologue": "4a6f686e2047616c74", "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1", "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a", "resp_prologue": "4a6f686e2047616c74", "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893", "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b", "handshake_hash": "1b7aefb1125762aa21a252890d00af54519638b76437444538f9a52f21e2e0dc", "messages": [{"payload": "4c756477696720766f6e204d69736573", "ciphertext": "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79444c756477696720766f6e204d69736573"}, {"payload": "4d757272617920526f746862617264", "ciphertext": "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f144808843757117acceb05bd7a45733bc22015c97a9d0cbaf41b80446d5988ff5127235d76b79eade70f473d6a4ef521fdcbeda5340d01e028ba793fc059f2724a83af05f12dda0448a7621a926b379a92477fd"}, {"payload": "462e20412e20486179656b", "ciphertext": "c90f1cf77eba4e50edb038991565e36c9758943a989229b6051244dc4fbecb6946744b401af2ee1a5881b65fbb87fd07cb6a328ececc9ce6ce84c399dc332d4fd521fa4bb7f467ce909395"}, {"payload": "4361726c204d656e676572", "ciphertext": "bc3fa77f6aca3e8466d7dc6bea10013e88a6a29add5132b461806c"}, {"payload": "4a65616e2d426170746973746520536179", "ciphertext": "250b01074cdfe0df2ecf8ccbf1737b15a2ddb5b52fd9a396604e9c793cee3b3bb9"}, {"payload": "457567656e2042f6686d20766f6e2042617765726b", "ciphertext": "449d4d433b3cdc3d02bf6fc881774b9df54366ebcffb9689bb13f14709822cd7ef42bcdb4d"}]},
{"protocol_name": "Noise_XX_25519_AESGCM_SHA512", "init_prologue": "4a6f686e2047616c74", "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1", "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a", "resp_prologue": "4a6f686e2047616c74", "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893", "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b", "handshake_hash": "39f00604ced1d119476899b3cde9b7c970ef862897396f31d5df4340f2d65c58816a3e58a26f18f3d686e4c1d451129790977e56d857a86ce4b9db635b535334", "messages": [{"payload": "4c756477696720766f6e204d69736573", "ciphertext": "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79444c756477696720766f6e204d69736573"}, {"payload": "4d757272617920526f746862617264", "ciphertext": "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f144808843fd25f21a1797f62ac8960e3b8b37ba21dfd9b202859ad8f0011a179a0054b50205997c6746578d5bd7e8a2a1a9fa068b77f36ca8b1417ec18ad342d9734eb94eb89915ce5e9768358d5e29d7c624da"}, {"payload": "462e20412e20486179656b", "ciphertext": "5daf793909ca9cd970345c1bcd7d1612278fa941d8f62761bbbe278b7a3130c6c523872960931080fd3472c0499c214f45f03bb3389cc0a181176289251c30d67f5b7a59a5920f7d1b8aed"}, {"payload": "4361726c204d656e676572", "ciphertext": "11a6e4405bf638c751b57d0714c7b5138ab09e939c345d05a7fa6b"}, {"payload": "4a65616e2d426170746973746520536179", "ciphertext": "f2b926f127ba4ba6b40dfbc86101b20bb120f8d59a5babd665824d9dee31571af4"}, {"payload": "457567656e2042f6686d20766f6e2042617765726b", "ciphertext": "3e4b185189bb0bf4b535431344ee0726726f8632ba59b78a6b0cecffdf00b7dfe28320dc05"}]},
{"protocol_name": "Noise_XX_25519_ChaChaPoly_BLAKE2b", "init_prologue": "4a6f686e2047616c74", "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1", "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a", "resp_prologue": "4a6f686e2047616c74", "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893", "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b", "handshake_hash": "8cf47d7b3cb5804c0109d48e8bcdbee2cbb65687d8ea2c92994ca361fb86151ad93627b98936cbb32de56e8abb21def3925011ac3e35db9cbeea73ab9a4392c2", "messages": [{"payload": "4c756477696720766f6e204d69736573", "ciphertext": "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79444c756477696720766f6e204d69736573"}, {"payload": "4d757272617920526f746862617264", "ciphertext": "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f1448088430505b6745ce64a5f33f0e8e3b83f11ce8802bca507f4f2d8b564dbe277e1966116e132faa2dfd70b8b077b9f94b913df5056ae1319469b824a98d54bbaa82c325595587064f978c4b6d104f7596e6f"}, {"payload": "462e20412e20486179656b", "ciphertext": "99579e1c1ee15e422a57ddd6b16d37087b17558e8369c18991b4b2ca3a824abf904cdcf5458b5431a75af034ca9e9b982de039eaaf156775e2d580cd4e5ebae89c3f8cb2594b556d8a8169"}, {"payload": "4361726c204d656e676572", "ciphertext": "fc56eea290b3f3a21aac0c70cd5787b5ee99be37d2f4d751329b55"}, {"payload": "4a65616e2d426170746973746520536179", "ciphertext": "bb31c9da10d5639a4cdb88a12f5c61de41bbc7df09bf75d94f8184fe4157f5c68f"}, {"payload": "457567656e2042f6686d20766f6e2042617765726b", "ciphertext": "f6199cadb152fb27f82be0a0891ec76a33598ae92a46cab2fb5a8ed5bf48b7f267f8370af7"}]},
{"protocol_name": "Noise_XX_25519_ChaChaPoly_BLAKE2s", "init_prologue": "4a6f686e2047616c74", "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1", "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a", "resp_prologue": "4a6f686e2047616c74", "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893", "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b", "handshake_hash": "6c4c56cf71612f72d05ceb96c0155e6f4ea54a26b504c93de632a2db4a49d200", "messages": [{"payload": "4c756477696720766f6e204d69736573", "ciphertext": "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79444c756477696720766f6e204d69736573"}, {"payload": "4d757272617920526f746862617264", "ciphertext": "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f1448088437c365eb362a1c991b0557fe8a7fb187d99346765d93ec63db6c1b01504ebeec55a2298d2dbff80eff034d20595153f63a196a6cead1e11b2bb13e336fa13616dd3e8b0a070c882ed3f1a78c7c06c93"}, {"payload": "462e20412e20486179656b", "ciphertext": "46c3307de83b014258717d97781c1f50936d8b7d50c0722a1739654d10392d415b670c114f79b9a4f80541570f77ce88802efa4220cff733e7b5668ba38059ec904b4b8eef9448085faf51"}, {"payload": "4361726c204d656e676572", "ciphertext": "d5e83adfaac5dc324a68f1862df54549e56d209fba707205f328b2"}, {"payload": "4a65616e2d426170746973746520536179", "ciphertext": "d102c9029b1f55c788f561ba7737afbccef9c9f1bf2f238167fd40ba9c1c134867"}, {"payload": "457567656e2042f6686d20766f6e2042617765726b", "ciphertext": "cb1ce80960382c6d5d5e740ffb724d1432f0310b200fb6f8424120f506092744baa415e155"}]},
{"protocol_name": "Noise_XX_25519_ChaChaPoly_SHA256", "init_prologue": "4a6f686e2047616c74", "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1", "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a", "resp_prologue": "4a6f686e2047616c74", "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893", "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b", "handshake_hash": "c8e5f64e846193be2a834104c2a009868d6c9f3bd3c186299888b488b2f1f58e", "messages": [{"payload": "4c756477696720766f6e204d69736573", "ciphertext": "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79444c756477696720766f6e204d69736573"}, {"payload": "4d757272617920526f746862617264", "ciphertext": "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f14480884381cbad1f276e038c48378ffce2b65285e08d6b68aaa3629a5a8639392490e5b9bd5269c2f1e4f488ed8831161f19b7815528f8982ffe09be9b5c412f8a0db50f8814c7194e83f23dbd8d162c9326ad"}, {"payload": "462e20412e20486179656b", "ciphertext": "c7195ffacac1307ff99046f219750fc47693e23c3cb08b89c2af808b444850a80ae475b9df0f169ae80a89be0865b57f58c9fea0d4ec82a286427402f113e4b6ae769a1d95941d49b25030"}, {"payload": "4361726c204d656e676572", "ciphertext": "96763ed773f8e47bb3712f0e29b3060ffc956ffc146cee53d5e1df"}, {"payload": "4a65616e2d426170746973746520536179", "ciphertext": "3e40f15f6f3a46ae446b253bf8b1d9ffb6ed9b174d272328ff91a7e2e5c79c07f5"}, {"payload": "457567656e2042f6686d20766f6e2042617765726b", "ciphertext": "eb3f3515110702e047a6c9da4478b6ead94873c11c0f2d710ddb3f09fce024b3a58502ae3f"}]},
{"protocol_name": "Noise_XX_25519_ChaChaPoly_SHA512", "init_prologue": "4a6f686e2047616c74", "init_static": "e61ef9919cde45dd5f82166404bd08e38bceb5dfdfded0a34c8df7ed542214d1", "init_ephemeral": "893e28b9dc6ca8d611ab664754b8ceb7bac5117349a4439a6b0569da977c464a", "resp_prologue": "4a6f686e2047616c74", "resp_static": "4a3acbfdb163dec651dfa3194dece676d437029c62a408b4c5ea9114246e4893", "resp_ephemeral": "bbdb4cdbd309f1a1f2e1456967fe288cadd6f712d65dc7b7793d5e63da6b375b", "handshake_hash": "b98d52b12437f34cfec8312fe038c869b5c4882dfe45fb064e746d88783e56a3773ee191e726776467ec3b309f0093f7e712a87062c625e6c8d766bb172cea42", "messages": [{"payload": "4c756477696720766f6e204d69736573", "ciphertext": "ca35def5ae56cec33dc2036731ab14896bc4c75dbb07a61f879f8e3afa4c79444c756477696720766f6e204d69736573"}, {"payload": "4d757272617920526f746862617264", "ciphertext": "95ebc60d2b1fa672c1f46a8aa265ef51bfe38e7ccb39ec5be34069f144808843d7c6169611117c6e843085d5ec1af406d58f75d17052f76fc87b7e624027b002be220520a7766451ec44fa8388d120354c0f8c8b8a83eb281d131cd231a5f3cc6a809c5dffb06cb8d792415336b4c0"}, {"payload": "462e20412e20486179656b", "ciphertext": "438696ce0ba3e21424cad39c48b89839fc102c64e3f3e81b6431c0c915d7983d0d7d87e611485ef5bf005c25a052289c949d3e1dd51b536bfda2eb3d14988f9c3291a1ac64b7b4cba0a019"}, {"payload": "4361726c204d656e676572", "ciphertext": "56430f48030039cfd44539edb61a3b87e1cd461a765cb539c3f4b6"}, {"payload": "4a65616e2d426170746973746520536179", "ciphertext": "0709391497714d94a8f62959fe15153996001daadbc1dec326a03ba8ff416b47f5"}, {"payload": "457567656e2042f6686d20766f6e2042617765726b", "ciphertext": "3d5f431ceee58c3ff1bdcdf874aaca9f564b743286a995ed03dffa8b65f33ac45c8c4b196d"}]}
]})json";

// Runs every vector of a {"vectors": [...]} document; what differed, and how many agreed.
std::pair<int, std::vector<std::string>> run_all(const std::string& text) {
    cJSON* root = cJSON_Parse(text.c_str());
    if (root == nullptr) return {0, {"not JSON"}};
    const cJSON* vectors = cJSON_GetObjectItemCaseSensitive(root, "vectors");
    int passed = 0;
    std::vector<std::string> failed;
    for (int at = 0; at < cJSON_GetArraySize(vectors); ++at) {
        const std::string said = run(cJSON_GetArrayItem(vectors, at));
        if (said.empty()) ++passed;
        else failed.push_back(said);
    }
    cJSON_Delete(root);
    return {passed, failed};
}

}  // namespace

UTest test_cacophony{"cacophony's vectors: handshakes, handshake hashes and transport, byte for byte", tag{"vectors"}, [] {
    std::ifstream in(data_dir() / "cacophony.json", std::ios::binary);
    if (!in) skip("data/cacophony.json is not reachable here (no host file system: the Web); the XX vectors below run");
    const auto [passed, failed] = run_all(std::string{std::istreambuf_iterator<char>(in), {}});
    for (const auto& line : failed) std::println("  {}", line);
    std::println("  {} of {} vectors agree", passed, passed + static_cast<int>(failed.size()));
    expect(eq(passed, 240));
    expect(failed.empty());
}};

UTest test_cacophony_xx{"cacophony's Noise_XX_25519 vectors, compiled in: every target runs them", tag{"vectors"}, [] {
    const auto [passed, failed] = run_all(std::string(xx_vectors));
    for (const auto& line : failed) std::println("  {}", line);
    expect(eq(passed, 8));
    expect(failed.empty());
}};

UTest test_xx{"Noise XX between fresh keys: the handshake, transport both ways, a changed byte refused", tag{"xx"}, [] {
    expect(eq(noise_init(), NOISE_ERROR_NONE));
    const char* name = "Noise_XX_25519_ChaChaPoly_BLAKE2b";
    NoiseHandshakeState* initiator = nullptr;
    NoiseHandshakeState* responder = nullptr;
    expect(eq(noise_handshakestate_new_by_name(&initiator, name, NOISE_ROLE_INITIATOR), NOISE_ERROR_NONE));
    expect(eq(noise_handshakestate_new_by_name(&responder, name, NOISE_ROLE_RESPONDER), NOISE_ERROR_NONE));
    expect(eq(noise_dhstate_generate_keypair(noise_handshakestate_get_local_keypair_dh(initiator)), NOISE_ERROR_NONE));
    expect(eq(noise_dhstate_generate_keypair(noise_handshakestate_get_local_keypair_dh(responder)), NOISE_ERROR_NONE));
    expect(eq(noise_handshakestate_start(initiator), NOISE_ERROR_NONE) && eq(noise_handshakestate_start(responder), NOISE_ERROR_NONE));
    std::array<std::uint8_t, 1024> message{}, payload{};
    for (int turn = 0; turn < 3; ++turn) {
        NoiseHandshakeState* send = turn % 2 == 0 ? initiator : responder;
        NoiseHandshakeState* receive = turn % 2 == 0 ? responder : initiator;
        expect(eq(noise_handshakestate_get_action(send), NOISE_ACTION_WRITE_MESSAGE));
        NoiseBuffer out{}, in{};
        noise_buffer_set_output(out, message.data(), message.size());
        expect(eq(noise_handshakestate_write_message(send, &out, nullptr), NOISE_ERROR_NONE));
        noise_buffer_set_output(in, payload.data(), payload.size());
        expect(eq(noise_handshakestate_read_message(receive, &out, &in), NOISE_ERROR_NONE));
    }
    expect(eq(noise_handshakestate_get_action(initiator), NOISE_ACTION_SPLIT));
    NoiseCipherState *send = nullptr, *receive = nullptr, *peer_send = nullptr, *peer_receive = nullptr;
    expect(eq(noise_handshakestate_split(initiator, &send, &receive), NOISE_ERROR_NONE));
    expect(eq(noise_handshakestate_split(responder, &peer_send, &peer_receive), NOISE_ERROR_NONE));
    const std::string_view hello = "hello over Noise";
    std::ranges::copy(hello, message.begin());
    NoiseBuffer buffer{};
    noise_buffer_set_inout(buffer, message.data(), hello.size(), message.size());
    expect(eq(noise_cipherstate_encrypt(send, &buffer), NOISE_ERROR_NONE));
    auto sealed = std::vector<std::uint8_t>(buffer.data, buffer.data + buffer.size);
    expect(eq(noise_cipherstate_decrypt(peer_receive, &buffer), NOISE_ERROR_NONE));
    expect(eq(std::string_view(reinterpret_cast<const char*>(buffer.data), buffer.size), hello));
    noise_buffer_set_inout(buffer, message.data(), hello.size(), message.size());
    expect(eq(noise_cipherstate_encrypt(peer_send, &buffer), NOISE_ERROR_NONE));
    buffer.data[0] ^= 1;
    expect(eq(noise_cipherstate_decrypt(receive, &buffer), NOISE_ERROR_MAC_FAILURE)) << "a changed byte";
    for (NoiseCipherState* state : {send, receive, peer_send, peer_receive}) noise_cipherstate_free(state);
    noise_handshakestate_free(initiator);
    noise_handshakestate_free(responder);
}};

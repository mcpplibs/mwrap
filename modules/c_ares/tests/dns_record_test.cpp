// The DNS message API of ares_dns_record.h, which needs no socket: build a response, put it on the wire, parse it
// back and read it. The enumerations and the record functions are upstream's own names.
#include <cstddef>
#include <string_view>

import mcpplibs.mwrap.c_ares;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

constexpr int ok = static_cast<int>(ARES_SUCCESS);

// A response to "example.com MX" with one answer, mail.example.com at preference 10, ttl 300.
ares_dns_record_t* build_response() {
    ares_dns_record_t* record = nullptr;
    if (ares_dns_record_create(&record, 0x2a2a, ARES_FLAG_QR | ARES_FLAG_RD, ARES_OPCODE_QUERY, ARES_RCODE_NOERROR) != ARES_SUCCESS)
        return nullptr;
    ares_dns_rr_t* answer = nullptr;
    if (ares_dns_record_query_add(record, "example.com", ARES_REC_TYPE_MX, ARES_CLASS_IN) != ARES_SUCCESS ||
        ares_dns_record_rr_add(&answer, record, ARES_SECTION_ANSWER, "example.com", ARES_REC_TYPE_MX, ARES_CLASS_IN, 300) !=
            ARES_SUCCESS ||
        ares_dns_rr_set_u16(answer, ARES_RR_MX_PREFERENCE, 10) != ARES_SUCCESS ||
        ares_dns_rr_set_str(answer, ARES_RR_MX_EXCHANGE, "mail.example.com") != ARES_SUCCESS) {
        ares_dns_record_destroy(record);
        return nullptr;
    }
    return record;
}

}  // namespace

UTest c_ares_dns_round_trip_test{"a DNS message: build, write, parse", tag{"dns"}, [] {
    ares_dns_record_t* built = build_response();
    expect(fatal(ne(built, nullptr))) << "building the record";

    unsigned char* wire = nullptr;
    std::size_t length = 0;
    expect(fatal(eq(static_cast<int>(ares_dns_write(built, &wire, &length)), ok)));
    // The 12-byte header comes first; the id is its first two bytes, big-endian.
    expect(fatal(ge(length, std::size_t{12})));
    expect(eq(static_cast<int>(wire[0]), 0x2a));
    expect(eq(static_cast<int>(wire[1]), 0x2a));

    ares_dns_record_t* parsed = nullptr;
    expect(fatal(eq(static_cast<int>(ares_dns_parse(wire, length, 0, &parsed)), ok)));
    ares_free_string(wire);
    ares_dns_record_destroy(built);

    expect(eq(static_cast<int>(ares_dns_record_get_id(parsed)), 0x2a2a));
    expect(ne(ares_dns_record_get_flags(parsed) & ARES_FLAG_QR, 0));
    expect(eq(static_cast<int>(ares_dns_record_query_cnt(parsed)), 1));
    expect(eq(static_cast<int>(ares_dns_record_rr_cnt(parsed, ARES_SECTION_ANSWER)), 1));

    const char* name = nullptr;
    ares_dns_rec_type_t type{};
    ares_dns_class_t qclass{};
    expect(eq(static_cast<int>(ares_dns_record_query_get(parsed, 0, &name, &type, &qclass)), ok));
    expect(eq(std::string_view{name}, "example.com"));
    expect(eq(static_cast<int>(type), static_cast<int>(ARES_REC_TYPE_MX)));
    expect(eq(static_cast<int>(qclass), static_cast<int>(ARES_CLASS_IN)));

    const ares_dns_rr_t* answer = ares_dns_record_rr_get(parsed, ARES_SECTION_ANSWER, 0);
    expect(fatal(ne(answer, nullptr)));
    expect(eq(std::string_view{ares_dns_rr_get_name(answer)}, "example.com"));
    expect(eq(static_cast<int>(ares_dns_rr_get_type(answer)), static_cast<int>(ARES_REC_TYPE_MX)));
    expect(eq(static_cast<int>(ares_dns_rr_get_ttl(answer)), 300));
    expect(eq(static_cast<int>(ares_dns_rr_get_u16(answer, ARES_RR_MX_PREFERENCE)), 10));
    expect(eq(std::string_view{ares_dns_rr_get_str(answer, ARES_RR_MX_EXCHANGE)}, "mail.example.com"));
    ares_dns_record_destroy(parsed);
}};

UTest c_ares_dns_names_test{"the names of types and sections", tag{"dns"}, [] {
    expect(eq(std::string_view{ares_dns_rec_type_tostr(ARES_REC_TYPE_MX)}, "MX"));
    expect(eq(std::string_view{ares_dns_rec_type_tostr(ARES_REC_TYPE_AAAA)}, "AAAA"));
    expect(eq(std::string_view{ares_dns_class_tostr(ARES_CLASS_IN)}, "IN"));
    expect(eq(std::string_view{ares_dns_section_tostr(ARES_SECTION_ANSWER)}, "ANSWER"));
}};

UTest c_ares_dns_refuses_junk_test{"a message that is not one is refused", tag{"dns"}, [] {
    const unsigned char junk[5] = {0xde, 0xad, 0xbe, 0xef, 0x00};  // shorter than a DNS header
    ares_dns_record_t* record = nullptr;
    expect(ne(static_cast<int>(ares_dns_parse(junk, sizeof junk, 0, &record)), ok));
    expect(eq(record, nullptr));
}};

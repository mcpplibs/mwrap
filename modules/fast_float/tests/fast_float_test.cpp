import std;
import mcpplibs.mwrap.fast_float;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest floats_and_special{"from_chars parses double, float, scientific, hex, subnormal, inf and nan", tag{"api"}, [] {
    const std::string_view sd = "3.141592653589793";
    double d = 0.0;
    auto rd = fast_float::from_chars(sd.data(), sd.data() + sd.size(), d);
    expect(eq(rd.ec, std::errc{}));
    expect(eq(rd.ptr, sd.data() + sd.size()));
    expect(eq(d, 3.141592653589793));

    const std::string_view sf = "-1.5e2";
    float f = 0.0f;
    auto rf = fast_float::from_chars(sf.data(), sf.data() + sf.size(), f);
    expect(eq(rf.ec, std::errc{}));
    expect(eq(f, -150.0f));

    // Hex float
    const std::string_view sh = "1.8p1";
    double hx = 0.0;
    auto rh = fast_float::from_chars(sh.data(), sh.data() + sh.size(), hx, fast_float::chars_format::hex);
    expect(eq(rh.ec, std::errc{}));
    expect(eq(hx, 3.0));

    // Exact big exponent fallback (exercises bigint path!)
    const std::string_view big = "1.234567890123456789012345678901234567890e+200";
    double bv = 0.0;
    auto rb = fast_float::from_chars(big.data(), big.data() + big.size(), bv);
    expect(eq(rb.ec, std::errc{}));
    expect(std::isfinite(bv));

    // inf / nan
    const std::string_view si = "inf";
    double iv = 0.0;
    expect(eq(fast_float::from_chars(si.data(), si.data() + si.size(), iv).ec, std::errc{}));
    expect(std::isinf(iv));

    const std::string_view sn = "nan";
    double nv = 0.0;
    expect(eq(fast_float::from_chars(sn.data(), sn.data() + sn.size(), nv).ec, std::errc{}));
    expect(std::isnan(nv));

    // Error paths
    const std::string_view bad = "xyz";
    expect(eq(fast_float::from_chars(bad.data(), bad.data() + bad.size(), d).ec, std::errc::invalid_argument));
    const std::string_view ovf = "1e500";
    expect(eq(fast_float::from_chars(ovf.data(), ovf.data() + ovf.size(), d).ec, std::errc::result_out_of_range));
}};

UTest integers_advanced_and_pow10{"from_chars integer, from_chars_advanced and integer_times_pow10", tag{"api"}, [] {
    const std::string_view si = "-9876543210";
    std::int64_t iv = 0;
    expect(eq(fast_float::from_chars(si.data(), si.data() + si.size(), iv).ec, std::errc{}));
    expect(eq(iv, -9876543210LL));

    const std::string_view sx = "deadbeef";
    std::uint32_t uv = 0;
    expect(eq(fast_float::from_chars(sx.data(), sx.data() + sx.size(), uv, 16).ec, std::errc{}));
    expect(eq(uv, 0xdeadbeefu));

    const std::string_view comma = "+12,5";
    double cv = 0.0;
    fast_float::parse_options opts{
        fast_float::chars_format::general | fast_float::chars_format::allow_leading_plus, ','};
    auto rc = fast_float::from_chars_advanced(comma.data(), comma.data() + comma.size(), cv, opts);
    expect(eq(rc.ec, std::errc{}));
    expect(eq(cv, 12.5));

    expect(eq(fast_float::integer_times_pow10(std::int64_t{42}, 3), 42000.0));
    expect(eq(fast_float::integer_times_pow10<float>(std::uint64_t{125}, -2), 1.25f));
}};

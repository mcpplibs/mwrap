import std;
import mcpplibs.mwrap.flatbuffers;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {
struct TestTable : flatbuffers::Table {
    bool Verify(flatbuffers::Verifier& v) const {
        return VerifyTableStart(v) &&
               VerifyOffset(v, 4) &&
               v.VerifyString(GetPointer<const flatbuffers::String*>(4)) &&
               VerifyOffset(v, 6) &&
               v.VerifyVector(GetPointer<const flatbuffers::Vector<std::int32_t>*>(6)) &&
               VerifyField<std::int32_t>(v, 8, 4) &&
               v.EndTable();
    }
};
}  // namespace

UTest flatbuffers_builder_api{"FlatBufferBuilder creates, verifies, and reads tables, strings and vectors", tag{"fb"}, [] {
    using namespace mcpplibs::mwrap::flatbuffers::macros;
    expect(eq(FLATBUFFERS_VERSION_MAJOR, 26));
    expect(eq(FLATBUFFERS_VERSION_MINOR, 12));
    expect(eq(FLATBUFFERS_VERSION_REVISION, 11));
    expect(eq(flatbuffers::kFileIdentifierLength, std::size_t{4}));
    expect(FLATBUFFERS_MAX_ALIGNMENT >= 16);

    flatbuffers::FlatBufferBuilder fbb(128);
    auto name = fbb.CreateString("mwrap");
    std::vector<std::int32_t> nums = {10, 20, 30, 40};
    auto vec = fbb.CreateVector(nums);

    auto start = fbb.StartTable();
    fbb.AddOffset(4, name);
    fbb.AddOffset(6, vec);
    fbb.AddElement<std::int32_t>(8, 42, 0);
    auto root_off = fbb.EndTable(start);
    fbb.Finish(flatbuffers::Offset<TestTable>(root_off), "MWFB");

    expect(fbb.GetSize() > 0);
    expect(flatbuffers::BufferHasIdentifier(fbb.GetBufferPointer(), "MWFB"));

    flatbuffers::Verifier verifier(fbb.GetBufferPointer(), fbb.GetSize());
    expect(verifier.VerifyBuffer<TestTable>("MWFB"));

    const auto* tbl = flatbuffers::GetRoot<TestTable>(fbb.GetBufferPointer());
    const auto* str = tbl->GetPointer<const flatbuffers::String*>(4);
    expect(str != nullptr);
    expect(eq(flatbuffers::GetString(str), std::string{"mwrap"}));
    expect(eq(flatbuffers::GetCstring(str), std::string_view{"mwrap"}));
    expect(eq(flatbuffers::GetStringView(str), std::string_view{"mwrap"}));
    expect(flatbuffers::StringLessThan("abc", 3, "abd", 3));

    const auto* rvec = tbl->GetPointer<const flatbuffers::Vector<std::int32_t>*>(6);
    expect(eq(flatbuffers::VectorLength(rvec), std::size_t{4}));
    expect(eq(rvec->Get(2), 30));
    expect(eq(tbl->GetField<std::int32_t>(8, 0), 42));
}};

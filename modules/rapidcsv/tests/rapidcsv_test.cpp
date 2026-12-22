import std;
import mcpplibs.mwrap.rapidcsv;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest parse_and_query_csv{"parse CSV from stream and query typed cells/columns", tag{"api"}, [] {
    std::istringstream in{
        "city,pop,lat\n"
        "Tokyo,37400,35.68\n"
        "Delhi,28514,28.61\n"
        "Shanghai,25582,31.23\n"
    };
    rapidcsv::Document doc{in};
    expect(fatal(eq(doc.GetRowCount(), std::size_t{3})));
    expect(fatal(eq(doc.GetColumnCount(), std::size_t{3})));
    expect(eq(doc.GetCell<std::string>("city", 0), std::string{"Tokyo"}));
    expect(eq(doc.GetCell<int>("pop", 1), 28514));
    expect(near(doc.GetCell<double>("lat", 2), 31.23, 1e-6));

    auto pops = doc.GetColumn<int>("pop");
    expect(fatal(eq(pops.size(), std::size_t{3})));
    expect(eq(pops[0] + pops[1] + pops[2], 91496));
}};

UTest custom_params_and_round_trip{"custom separator, row labels, mutate and save round trip", tag{"api"}, [] {
    std::istringstream in{
        "# comment line\n"
        "id;name;value\n"
        "a;alpha;10\n"
        "b;beta;20\n"
    };
    rapidcsv::Document doc{
        in,
        rapidcsv::LabelParams{0, 0},
        rapidcsv::SeparatorParams{';'},
        rapidcsv::ConverterParams{},
        rapidcsv::LineReaderParams{true, '#'},
    };
    expect(eq(doc.GetCell<int>("value", "a"), 10));
    doc.SetCell<int>("value", "b", 99);

    std::ostringstream out;
    doc.Save(out);
    std::istringstream again{out.str()};
    rapidcsv::Document doc2{again, rapidcsv::LabelParams{0, 0}, rapidcsv::SeparatorParams{';'}};
    expect(eq(doc2.GetCell<int>("value", "b"), 99));
    expect(eq(doc2.GetCell<std::string>("name", "a"), std::string{"alpha"}));
}};

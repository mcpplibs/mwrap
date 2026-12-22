// mcpplibs.mwrap.rapidcsv — rapidcsv 9.07, the single-header C++ CSV parser, as a C++23 module.
// Every exported name is the upstream declaration in namespace rapidcsv, unchanged; no macro header.
module;
#include <rapidcsv.h>

export module mcpplibs.mwrap.rapidcsv;

export namespace rapidcsv {
// types
using ::rapidcsv::ConvFunc;
using ::rapidcsv::Converter;
using ::rapidcsv::ConverterParams;
using ::rapidcsv::Document;
using ::rapidcsv::LabelParams;
using ::rapidcsv::LineReaderParams;
using ::rapidcsv::SeparatorParams;
using ::rapidcsv::no_converter;
}

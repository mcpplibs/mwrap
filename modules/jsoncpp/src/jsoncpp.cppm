// mcpplibs.mwrap.jsoncpp — JsonCpp 1.9.8, the C++ JSON parser and writer, as a C++23 module.
// Every exported name is the upstream declaration in namespace Json, unchanged; value macros live
// in mcpplibs::mwrap::jsoncpp::macros, re-exported here.
module;
#include <json/json.h>

export module mcpplibs.mwrap.jsoncpp;

export import mcpplibs.mwrap.jsoncpp.macros;

export namespace Json {
// types
using ::Json::Allocator;
using ::Json::ArrayIndex;
using ::Json::CharReader;
using ::Json::CharReaderBuilder;
using ::Json::CommentPlacement;
using ::Json::ConstMemberProxy;
using ::Json::Exception;
using ::Json::FastWriter;
using ::Json::Features;
using ::Json::IStream;
using ::Json::IStringStream;
using ::Json::Int;
using ::Json::Int64;
using ::Json::LargestInt;
using ::Json::LargestUInt;
using ::Json::LogicError;
using ::Json::MemberProxy;
using ::Json::OStream;
using ::Json::OStringStream;
using ::Json::Path;
using ::Json::PathArgument;
using ::Json::PrecisionType;
using ::Json::Reader;
using ::Json::RuntimeError;
using ::Json::SecureAllocator;
using ::Json::StaticString;
using ::Json::StreamWriter;
using ::Json::StreamWriterBuilder;
using ::Json::String;
using ::Json::StyledStreamWriter;
using ::Json::StyledWriter;
using ::Json::UInt;
using ::Json::UInt64;
using ::Json::Value;
using ::Json::ValueConstIterator;
using ::Json::ValueConstMembersIterator;
using ::Json::ValueConstMembersView;
using ::Json::ValueIterator;
using ::Json::ValueIteratorBase;
using ::Json::ValueMembersIterator;
using ::Json::ValueMembersView;
using ::Json::ValueType;
using ::Json::Writer;
// enumerators
using ::Json::arrayValue;
using ::Json::booleanValue;
using ::Json::commentAfter;
using ::Json::commentAfterOnSameLine;
using ::Json::commentBefore;
using ::Json::decimalPlaces;
using ::Json::intValue;
using ::Json::nullValue;
using ::Json::numberOfCommentPlacement;
using ::Json::objectValue;
using ::Json::realValue;
using ::Json::significantDigits;
using ::Json::stringValue;
using ::Json::uintValue;
// functions
using ::Json::operator!=;
using ::Json::operator<<;
using ::Json::operator==;
using ::Json::operator>>;
using ::Json::parseFromStream;
using ::Json::swap;
using ::Json::throwLogicError;
using ::Json::throwRuntimeError;
using ::Json::valueToQuotedString;
using ::Json::valueToString;
using ::Json::version;
using ::Json::writeString;
}

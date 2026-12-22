// For the export audit only: the headers include <trantor/exports.h>, which CMake generates and
// compat.trantor writes at build time; the upstream archive the audit reads has no such file.
#pragma once
#define TRANTOR_EXPORT
#define TRANTOR_NO_EXPORT
#define TRANTOR_DEPRECATED __attribute__((__deprecated__))
#define TRANTOR_DEPRECATED_EXPORT TRANTOR_DEPRECATED
#define TRANTOR_DEPRECATED_NO_EXPORT TRANTOR_DEPRECATED

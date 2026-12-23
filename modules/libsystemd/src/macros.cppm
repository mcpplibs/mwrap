// mcpplibs.mwrap.libsystemd.macros — the constants of the <systemd/sd-*.h> headers under their original names in
// mcpplibs::mwrap::libsystemd::macros (a named module cannot export a macro).
module;
#include <systemd/sd-bus.h>
#include <systemd/sd-bus-protocol.h>
#include <systemd/sd-bus-vtable.h>
#include <systemd/sd-daemon.h>
#include <systemd/sd-device.h>
#include <systemd/sd-dlopen.h>
#include <systemd/sd-event.h>
#include <systemd/sd-gpt.h>
#include <systemd/sd-hwdb.h>
#include <systemd/sd-id128.h>
#include <systemd/sd-journal.h>
#include <systemd/sd-json.h>
#include <systemd/sd-login.h>
#include <systemd/sd-messages.h>
#include <systemd/sd-path.h>
#include <systemd/sd-varlink.h>
#include <systemd/sd-varlink-idl.h>

namespace mwrap_libsystemd_capture {
inline constexpr auto value_SD_ALERT = (SD_ALERT);
inline ::sd_bus* const value_SD_BUS_DEFAULT = SD_BUS_DEFAULT;
inline ::sd_bus* const value_SD_BUS_DEFAULT_SYSTEM = SD_BUS_DEFAULT_SYSTEM;
inline ::sd_bus* const value_SD_BUS_DEFAULT_USER = SD_BUS_DEFAULT_USER;
inline constexpr auto value_SD_BUS_ERROR_ACCESS_DENIED = (SD_BUS_ERROR_ACCESS_DENIED);
inline constexpr auto value_SD_BUS_ERROR_ADDRESS_IN_USE = (SD_BUS_ERROR_ADDRESS_IN_USE);
inline constexpr auto value_SD_BUS_ERROR_AUTH_FAILED = (SD_BUS_ERROR_AUTH_FAILED);
inline constexpr auto value_SD_BUS_ERROR_BAD_ADDRESS = (SD_BUS_ERROR_BAD_ADDRESS);
inline constexpr auto value_SD_BUS_ERROR_DISCONNECTED = (SD_BUS_ERROR_DISCONNECTED);
inline constexpr auto value_SD_BUS_ERROR_FAILED = (SD_BUS_ERROR_FAILED);
inline constexpr auto value_SD_BUS_ERROR_FILE_EXISTS = (SD_BUS_ERROR_FILE_EXISTS);
inline constexpr auto value_SD_BUS_ERROR_FILE_NOT_FOUND = (SD_BUS_ERROR_FILE_NOT_FOUND);
inline constexpr auto value_SD_BUS_ERROR_INCONSISTENT_MESSAGE = (SD_BUS_ERROR_INCONSISTENT_MESSAGE);
inline constexpr auto value_SD_BUS_ERROR_INTERACTIVE_AUTHORIZATION_REQUIRED = (SD_BUS_ERROR_INTERACTIVE_AUTHORIZATION_REQUIRED);
inline constexpr auto value_SD_BUS_ERROR_INVALID_ARGS = (SD_BUS_ERROR_INVALID_ARGS);
inline constexpr auto value_SD_BUS_ERROR_INVALID_FILE_CONTENT = (SD_BUS_ERROR_INVALID_FILE_CONTENT);
inline constexpr auto value_SD_BUS_ERROR_INVALID_SIGNATURE = (SD_BUS_ERROR_INVALID_SIGNATURE);
inline constexpr auto value_SD_BUS_ERROR_IO_ERROR = (SD_BUS_ERROR_IO_ERROR);
inline constexpr auto value_SD_BUS_ERROR_LIMITS_EXCEEDED = (SD_BUS_ERROR_LIMITS_EXCEEDED);
inline constexpr auto value_SD_BUS_ERROR_MATCH_RULE_INVALID = (SD_BUS_ERROR_MATCH_RULE_INVALID);
inline constexpr auto value_SD_BUS_ERROR_MATCH_RULE_NOT_FOUND = (SD_BUS_ERROR_MATCH_RULE_NOT_FOUND);
inline constexpr auto value_SD_BUS_ERROR_NAME_HAS_NO_OWNER = (SD_BUS_ERROR_NAME_HAS_NO_OWNER);
inline constexpr auto value_SD_BUS_ERROR_NOT_SUPPORTED = (SD_BUS_ERROR_NOT_SUPPORTED);
inline constexpr auto value_SD_BUS_ERROR_NO_MEMORY = (SD_BUS_ERROR_NO_MEMORY);
inline constexpr auto value_SD_BUS_ERROR_NO_NETWORK = (SD_BUS_ERROR_NO_NETWORK);
inline constexpr auto value_SD_BUS_ERROR_NO_REPLY = (SD_BUS_ERROR_NO_REPLY);
inline constexpr auto value_SD_BUS_ERROR_NO_SERVER = (SD_BUS_ERROR_NO_SERVER);
inline constexpr auto value_SD_BUS_ERROR_NULL = (SD_BUS_ERROR_NULL);
inline constexpr auto value_SD_BUS_ERROR_OBJECT_PATH_IN_USE = (SD_BUS_ERROR_OBJECT_PATH_IN_USE);
inline constexpr auto value_SD_BUS_ERROR_PROPERTY_READ_ONLY = (SD_BUS_ERROR_PROPERTY_READ_ONLY);
inline constexpr auto value_SD_BUS_ERROR_SELINUX_SECURITY_CONTEXT_UNKNOWN = (SD_BUS_ERROR_SELINUX_SECURITY_CONTEXT_UNKNOWN);
inline constexpr auto value_SD_BUS_ERROR_SERVICE_UNKNOWN = (SD_BUS_ERROR_SERVICE_UNKNOWN);
inline constexpr auto value_SD_BUS_ERROR_TIMED_OUT = (SD_BUS_ERROR_TIMED_OUT);
inline constexpr auto value_SD_BUS_ERROR_TIMEOUT = (SD_BUS_ERROR_TIMEOUT);
inline constexpr auto value_SD_BUS_ERROR_UNIX_PROCESS_ID_UNKNOWN = (SD_BUS_ERROR_UNIX_PROCESS_ID_UNKNOWN);
inline constexpr auto value_SD_BUS_ERROR_UNKNOWN_INTERFACE = (SD_BUS_ERROR_UNKNOWN_INTERFACE);
inline constexpr auto value_SD_BUS_ERROR_UNKNOWN_METHOD = (SD_BUS_ERROR_UNKNOWN_METHOD);
inline constexpr auto value_SD_BUS_ERROR_UNKNOWN_OBJECT = (SD_BUS_ERROR_UNKNOWN_OBJECT);
inline constexpr auto value_SD_BUS_ERROR_UNKNOWN_PROPERTY = (SD_BUS_ERROR_UNKNOWN_PROPERTY);
inline constexpr auto value_SD_BUS_MAXIMUM_NAME_LENGTH = (SD_BUS_MAXIMUM_NAME_LENGTH);
inline constexpr auto value_SD_BUS_MAXIMUM_SIGNATURE_LENGTH = (SD_BUS_MAXIMUM_SIGNATURE_LENGTH);
inline constexpr auto value_SD_BUS_NO_ARGS = (SD_BUS_NO_ARGS);
inline constexpr auto value_SD_BUS_NO_RESULT = (SD_BUS_NO_RESULT);
inline constexpr auto value_SD_CRIT = (SD_CRIT);
inline constexpr auto value_SD_DEBUG = (SD_DEBUG);
inline constexpr auto value_SD_ELF_NOTE_DLOPEN_PRIORITY_RECOMMENDED = (SD_ELF_NOTE_DLOPEN_PRIORITY_RECOMMENDED);
inline constexpr auto value_SD_ELF_NOTE_DLOPEN_PRIORITY_REQUIRED = (SD_ELF_NOTE_DLOPEN_PRIORITY_REQUIRED);
inline constexpr auto value_SD_ELF_NOTE_DLOPEN_PRIORITY_SUGGESTED = (SD_ELF_NOTE_DLOPEN_PRIORITY_SUGGESTED);
inline constexpr auto value_SD_ELF_NOTE_DLOPEN_TYPE = (SD_ELF_NOTE_DLOPEN_TYPE);
inline constexpr auto value_SD_ELF_NOTE_DLOPEN_VENDOR = (SD_ELF_NOTE_DLOPEN_VENDOR);
inline constexpr auto value_SD_EMERG = (SD_EMERG);
inline constexpr auto value_SD_ERR = (SD_ERR);
inline ::sd_event* const value_SD_EVENT_DEFAULT = SD_EVENT_DEFAULT;
inline constexpr auto value_SD_EVENT_SIGNAL_PROCMASK = (SD_EVENT_SIGNAL_PROCMASK);
inline constexpr auto value_SD_GPT_ESP = (SD_GPT_ESP);
inline constexpr auto value_SD_GPT_ESP_STR = (SD_GPT_ESP_STR);
inline constexpr auto value_SD_GPT_FLAG_GROWFS = (SD_GPT_FLAG_GROWFS);
inline constexpr auto value_SD_GPT_FLAG_LEGACY_BIOS_BOOTABLE = (SD_GPT_FLAG_LEGACY_BIOS_BOOTABLE);
inline constexpr auto value_SD_GPT_FLAG_NO_AUTO = (SD_GPT_FLAG_NO_AUTO);
inline constexpr auto value_SD_GPT_FLAG_NO_BLOCK_IO_PROTOCOL = (SD_GPT_FLAG_NO_BLOCK_IO_PROTOCOL);
inline constexpr auto value_SD_GPT_FLAG_READ_ONLY = (SD_GPT_FLAG_READ_ONLY);
inline constexpr auto value_SD_GPT_FLAG_REQUIRED_PARTITION = (SD_GPT_FLAG_REQUIRED_PARTITION);
inline constexpr auto value_SD_GPT_HOME = (SD_GPT_HOME);
inline constexpr auto value_SD_GPT_HOME_STR = (SD_GPT_HOME_STR);
inline constexpr auto value_SD_GPT_LINUX_GENERIC = (SD_GPT_LINUX_GENERIC);
inline constexpr auto value_SD_GPT_LINUX_GENERIC_STR = (SD_GPT_LINUX_GENERIC_STR);
inline constexpr auto value_SD_GPT_ROOT_ALPHA = (SD_GPT_ROOT_ALPHA);
inline constexpr auto value_SD_GPT_ROOT_ALPHA_VERITY = (SD_GPT_ROOT_ALPHA_VERITY);
inline constexpr auto value_SD_GPT_ROOT_ALPHA_VERITY_SIG = (SD_GPT_ROOT_ALPHA_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_ARC = (SD_GPT_ROOT_ARC);
inline constexpr auto value_SD_GPT_ROOT_ARC_VERITY = (SD_GPT_ROOT_ARC_VERITY);
inline constexpr auto value_SD_GPT_ROOT_ARC_VERITY_SIG = (SD_GPT_ROOT_ARC_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_ARM = (SD_GPT_ROOT_ARM);
inline constexpr auto value_SD_GPT_ROOT_ARM64 = (SD_GPT_ROOT_ARM64);
inline constexpr auto value_SD_GPT_ROOT_ARM64_VERITY = (SD_GPT_ROOT_ARM64_VERITY);
inline constexpr auto value_SD_GPT_ROOT_ARM64_VERITY_SIG = (SD_GPT_ROOT_ARM64_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_ARM_VERITY = (SD_GPT_ROOT_ARM_VERITY);
inline constexpr auto value_SD_GPT_ROOT_ARM_VERITY_SIG = (SD_GPT_ROOT_ARM_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_IA64 = (SD_GPT_ROOT_IA64);
inline constexpr auto value_SD_GPT_ROOT_IA64_VERITY = (SD_GPT_ROOT_IA64_VERITY);
inline constexpr auto value_SD_GPT_ROOT_IA64_VERITY_SIG = (SD_GPT_ROOT_IA64_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_LOONGARCH64 = (SD_GPT_ROOT_LOONGARCH64);
inline constexpr auto value_SD_GPT_ROOT_LOONGARCH64_VERITY = (SD_GPT_ROOT_LOONGARCH64_VERITY);
inline constexpr auto value_SD_GPT_ROOT_LOONGARCH64_VERITY_SIG = (SD_GPT_ROOT_LOONGARCH64_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_MIPS = (SD_GPT_ROOT_MIPS);
inline constexpr auto value_SD_GPT_ROOT_MIPS64 = (SD_GPT_ROOT_MIPS64);
inline constexpr auto value_SD_GPT_ROOT_MIPS64_LE = (SD_GPT_ROOT_MIPS64_LE);
inline constexpr auto value_SD_GPT_ROOT_MIPS64_LE_VERITY = (SD_GPT_ROOT_MIPS64_LE_VERITY);
inline constexpr auto value_SD_GPT_ROOT_MIPS64_LE_VERITY_SIG = (SD_GPT_ROOT_MIPS64_LE_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_MIPS64_VERITY = (SD_GPT_ROOT_MIPS64_VERITY);
inline constexpr auto value_SD_GPT_ROOT_MIPS64_VERITY_SIG = (SD_GPT_ROOT_MIPS64_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_MIPS_LE = (SD_GPT_ROOT_MIPS_LE);
inline constexpr auto value_SD_GPT_ROOT_MIPS_LE_VERITY = (SD_GPT_ROOT_MIPS_LE_VERITY);
inline constexpr auto value_SD_GPT_ROOT_MIPS_LE_VERITY_SIG = (SD_GPT_ROOT_MIPS_LE_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_MIPS_VERITY = (SD_GPT_ROOT_MIPS_VERITY);
inline constexpr auto value_SD_GPT_ROOT_MIPS_VERITY_SIG = (SD_GPT_ROOT_MIPS_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_NATIVE = (SD_GPT_ROOT_NATIVE);
inline constexpr auto value_SD_GPT_ROOT_NATIVE_VERITY = (SD_GPT_ROOT_NATIVE_VERITY);
inline constexpr auto value_SD_GPT_ROOT_NATIVE_VERITY_SIG = (SD_GPT_ROOT_NATIVE_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_PARISC = (SD_GPT_ROOT_PARISC);
inline constexpr auto value_SD_GPT_ROOT_PARISC_VERITY = (SD_GPT_ROOT_PARISC_VERITY);
inline constexpr auto value_SD_GPT_ROOT_PARISC_VERITY_SIG = (SD_GPT_ROOT_PARISC_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_PPC = (SD_GPT_ROOT_PPC);
inline constexpr auto value_SD_GPT_ROOT_PPC64 = (SD_GPT_ROOT_PPC64);
inline constexpr auto value_SD_GPT_ROOT_PPC64_LE = (SD_GPT_ROOT_PPC64_LE);
inline constexpr auto value_SD_GPT_ROOT_PPC64_LE_VERITY = (SD_GPT_ROOT_PPC64_LE_VERITY);
inline constexpr auto value_SD_GPT_ROOT_PPC64_LE_VERITY_SIG = (SD_GPT_ROOT_PPC64_LE_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_PPC64_VERITY = (SD_GPT_ROOT_PPC64_VERITY);
inline constexpr auto value_SD_GPT_ROOT_PPC64_VERITY_SIG = (SD_GPT_ROOT_PPC64_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_PPC_VERITY = (SD_GPT_ROOT_PPC_VERITY);
inline constexpr auto value_SD_GPT_ROOT_PPC_VERITY_SIG = (SD_GPT_ROOT_PPC_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_RISCV32 = (SD_GPT_ROOT_RISCV32);
inline constexpr auto value_SD_GPT_ROOT_RISCV32_VERITY = (SD_GPT_ROOT_RISCV32_VERITY);
inline constexpr auto value_SD_GPT_ROOT_RISCV32_VERITY_SIG = (SD_GPT_ROOT_RISCV32_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_RISCV64 = (SD_GPT_ROOT_RISCV64);
inline constexpr auto value_SD_GPT_ROOT_RISCV64_VERITY = (SD_GPT_ROOT_RISCV64_VERITY);
inline constexpr auto value_SD_GPT_ROOT_RISCV64_VERITY_SIG = (SD_GPT_ROOT_RISCV64_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_S390 = (SD_GPT_ROOT_S390);
inline constexpr auto value_SD_GPT_ROOT_S390X = (SD_GPT_ROOT_S390X);
inline constexpr auto value_SD_GPT_ROOT_S390X_VERITY = (SD_GPT_ROOT_S390X_VERITY);
inline constexpr auto value_SD_GPT_ROOT_S390X_VERITY_SIG = (SD_GPT_ROOT_S390X_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_S390_VERITY = (SD_GPT_ROOT_S390_VERITY);
inline constexpr auto value_SD_GPT_ROOT_S390_VERITY_SIG = (SD_GPT_ROOT_S390_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_SECONDARY = (SD_GPT_ROOT_SECONDARY);
inline constexpr auto value_SD_GPT_ROOT_SECONDARY_VERITY = (SD_GPT_ROOT_SECONDARY_VERITY);
inline constexpr auto value_SD_GPT_ROOT_SECONDARY_VERITY_SIG = (SD_GPT_ROOT_SECONDARY_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_TILEGX = (SD_GPT_ROOT_TILEGX);
inline constexpr auto value_SD_GPT_ROOT_TILEGX_VERITY = (SD_GPT_ROOT_TILEGX_VERITY);
inline constexpr auto value_SD_GPT_ROOT_TILEGX_VERITY_SIG = (SD_GPT_ROOT_TILEGX_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_X86 = (SD_GPT_ROOT_X86);
inline constexpr auto value_SD_GPT_ROOT_X86_64 = (SD_GPT_ROOT_X86_64);
inline constexpr auto value_SD_GPT_ROOT_X86_64_VERITY = (SD_GPT_ROOT_X86_64_VERITY);
inline constexpr auto value_SD_GPT_ROOT_X86_64_VERITY_SIG = (SD_GPT_ROOT_X86_64_VERITY_SIG);
inline constexpr auto value_SD_GPT_ROOT_X86_VERITY = (SD_GPT_ROOT_X86_VERITY);
inline constexpr auto value_SD_GPT_ROOT_X86_VERITY_SIG = (SD_GPT_ROOT_X86_VERITY_SIG);
inline constexpr auto value_SD_GPT_SRV = (SD_GPT_SRV);
inline constexpr auto value_SD_GPT_SRV_STR = (SD_GPT_SRV_STR);
inline constexpr auto value_SD_GPT_SWAP = (SD_GPT_SWAP);
inline constexpr auto value_SD_GPT_SWAP_STR = (SD_GPT_SWAP_STR);
inline constexpr auto value_SD_GPT_TMP = (SD_GPT_TMP);
inline constexpr auto value_SD_GPT_TMP_STR = (SD_GPT_TMP_STR);
inline constexpr auto value_SD_GPT_USER_HOME = (SD_GPT_USER_HOME);
inline constexpr auto value_SD_GPT_USER_HOME_STR = (SD_GPT_USER_HOME_STR);
inline constexpr auto value_SD_GPT_USR_ALPHA = (SD_GPT_USR_ALPHA);
inline constexpr auto value_SD_GPT_USR_ALPHA_VERITY = (SD_GPT_USR_ALPHA_VERITY);
inline constexpr auto value_SD_GPT_USR_ALPHA_VERITY_SIG = (SD_GPT_USR_ALPHA_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_ARC = (SD_GPT_USR_ARC);
inline constexpr auto value_SD_GPT_USR_ARC_VERITY = (SD_GPT_USR_ARC_VERITY);
inline constexpr auto value_SD_GPT_USR_ARC_VERITY_SIG = (SD_GPT_USR_ARC_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_ARM = (SD_GPT_USR_ARM);
inline constexpr auto value_SD_GPT_USR_ARM64 = (SD_GPT_USR_ARM64);
inline constexpr auto value_SD_GPT_USR_ARM64_VERITY = (SD_GPT_USR_ARM64_VERITY);
inline constexpr auto value_SD_GPT_USR_ARM64_VERITY_SIG = (SD_GPT_USR_ARM64_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_ARM_VERITY = (SD_GPT_USR_ARM_VERITY);
inline constexpr auto value_SD_GPT_USR_ARM_VERITY_SIG = (SD_GPT_USR_ARM_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_IA64 = (SD_GPT_USR_IA64);
inline constexpr auto value_SD_GPT_USR_IA64_VERITY = (SD_GPT_USR_IA64_VERITY);
inline constexpr auto value_SD_GPT_USR_IA64_VERITY_SIG = (SD_GPT_USR_IA64_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_LOONGARCH64 = (SD_GPT_USR_LOONGARCH64);
inline constexpr auto value_SD_GPT_USR_LOONGARCH64_VERITY = (SD_GPT_USR_LOONGARCH64_VERITY);
inline constexpr auto value_SD_GPT_USR_LOONGARCH64_VERITY_SIG = (SD_GPT_USR_LOONGARCH64_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_MIPS = (SD_GPT_USR_MIPS);
inline constexpr auto value_SD_GPT_USR_MIPS64 = (SD_GPT_USR_MIPS64);
inline constexpr auto value_SD_GPT_USR_MIPS64_LE = (SD_GPT_USR_MIPS64_LE);
inline constexpr auto value_SD_GPT_USR_MIPS64_LE_VERITY = (SD_GPT_USR_MIPS64_LE_VERITY);
inline constexpr auto value_SD_GPT_USR_MIPS64_LE_VERITY_SIG = (SD_GPT_USR_MIPS64_LE_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_MIPS64_VERITY = (SD_GPT_USR_MIPS64_VERITY);
inline constexpr auto value_SD_GPT_USR_MIPS64_VERITY_SIG = (SD_GPT_USR_MIPS64_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_MIPS_LE = (SD_GPT_USR_MIPS_LE);
inline constexpr auto value_SD_GPT_USR_MIPS_LE_VERITY = (SD_GPT_USR_MIPS_LE_VERITY);
inline constexpr auto value_SD_GPT_USR_MIPS_LE_VERITY_SIG = (SD_GPT_USR_MIPS_LE_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_MIPS_VERITY = (SD_GPT_USR_MIPS_VERITY);
inline constexpr auto value_SD_GPT_USR_MIPS_VERITY_SIG = (SD_GPT_USR_MIPS_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_NATIVE = (SD_GPT_USR_NATIVE);
inline constexpr auto value_SD_GPT_USR_NATIVE_VERITY = (SD_GPT_USR_NATIVE_VERITY);
inline constexpr auto value_SD_GPT_USR_NATIVE_VERITY_SIG = (SD_GPT_USR_NATIVE_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_PARISC = (SD_GPT_USR_PARISC);
inline constexpr auto value_SD_GPT_USR_PARISC_VERITY = (SD_GPT_USR_PARISC_VERITY);
inline constexpr auto value_SD_GPT_USR_PARISC_VERITY_SIG = (SD_GPT_USR_PARISC_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_PPC = (SD_GPT_USR_PPC);
inline constexpr auto value_SD_GPT_USR_PPC64 = (SD_GPT_USR_PPC64);
inline constexpr auto value_SD_GPT_USR_PPC64_LE = (SD_GPT_USR_PPC64_LE);
inline constexpr auto value_SD_GPT_USR_PPC64_LE_VERITY = (SD_GPT_USR_PPC64_LE_VERITY);
inline constexpr auto value_SD_GPT_USR_PPC64_LE_VERITY_SIG = (SD_GPT_USR_PPC64_LE_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_PPC64_VERITY = (SD_GPT_USR_PPC64_VERITY);
inline constexpr auto value_SD_GPT_USR_PPC64_VERITY_SIG = (SD_GPT_USR_PPC64_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_PPC_VERITY = (SD_GPT_USR_PPC_VERITY);
inline constexpr auto value_SD_GPT_USR_PPC_VERITY_SIG = (SD_GPT_USR_PPC_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_RISCV32 = (SD_GPT_USR_RISCV32);
inline constexpr auto value_SD_GPT_USR_RISCV32_VERITY = (SD_GPT_USR_RISCV32_VERITY);
inline constexpr auto value_SD_GPT_USR_RISCV32_VERITY_SIG = (SD_GPT_USR_RISCV32_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_RISCV64 = (SD_GPT_USR_RISCV64);
inline constexpr auto value_SD_GPT_USR_RISCV64_VERITY = (SD_GPT_USR_RISCV64_VERITY);
inline constexpr auto value_SD_GPT_USR_RISCV64_VERITY_SIG = (SD_GPT_USR_RISCV64_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_S390 = (SD_GPT_USR_S390);
inline constexpr auto value_SD_GPT_USR_S390X = (SD_GPT_USR_S390X);
inline constexpr auto value_SD_GPT_USR_S390X_VERITY = (SD_GPT_USR_S390X_VERITY);
inline constexpr auto value_SD_GPT_USR_S390X_VERITY_SIG = (SD_GPT_USR_S390X_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_S390_VERITY = (SD_GPT_USR_S390_VERITY);
inline constexpr auto value_SD_GPT_USR_S390_VERITY_SIG = (SD_GPT_USR_S390_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_SECONDARY = (SD_GPT_USR_SECONDARY);
inline constexpr auto value_SD_GPT_USR_SECONDARY_VERITY = (SD_GPT_USR_SECONDARY_VERITY);
inline constexpr auto value_SD_GPT_USR_SECONDARY_VERITY_SIG = (SD_GPT_USR_SECONDARY_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_TILEGX = (SD_GPT_USR_TILEGX);
inline constexpr auto value_SD_GPT_USR_TILEGX_VERITY = (SD_GPT_USR_TILEGX_VERITY);
inline constexpr auto value_SD_GPT_USR_TILEGX_VERITY_SIG = (SD_GPT_USR_TILEGX_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_X86 = (SD_GPT_USR_X86);
inline constexpr auto value_SD_GPT_USR_X86_64 = (SD_GPT_USR_X86_64);
inline constexpr auto value_SD_GPT_USR_X86_64_VERITY = (SD_GPT_USR_X86_64_VERITY);
inline constexpr auto value_SD_GPT_USR_X86_64_VERITY_SIG = (SD_GPT_USR_X86_64_VERITY_SIG);
inline constexpr auto value_SD_GPT_USR_X86_VERITY = (SD_GPT_USR_X86_VERITY);
inline constexpr auto value_SD_GPT_USR_X86_VERITY_SIG = (SD_GPT_USR_X86_VERITY_SIG);
inline constexpr auto value_SD_GPT_VAR = (SD_GPT_VAR);
inline constexpr auto value_SD_GPT_VAR_STR = (SD_GPT_VAR_STR);
inline constexpr auto value_SD_GPT_XBOOTLDR = (SD_GPT_XBOOTLDR);
inline constexpr auto value_SD_GPT_XBOOTLDR_STR = (SD_GPT_XBOOTLDR_STR);
inline constexpr auto value_SD_ID128_ALLF = (SD_ID128_ALLF);
inline constexpr auto value_SD_ID128_FORMAT_STR = (SD_ID128_FORMAT_STR);
inline constexpr auto value_SD_ID128_NULL = (SD_ID128_NULL);
inline constexpr auto value_SD_ID128_STRING_MAX = (SD_ID128_STRING_MAX);
inline constexpr auto value_SD_ID128_UUID_FORMAT_STR = (SD_ID128_UUID_FORMAT_STR);
inline constexpr auto value_SD_ID128_UUID_STRING_MAX = (SD_ID128_UUID_STRING_MAX);
inline constexpr auto value_SD_INFO = (SD_INFO);
inline constexpr auto value_SD_JSON_BUILD_EMPTY_ARRAY = (SD_JSON_BUILD_EMPTY_ARRAY);
inline constexpr auto value_SD_JSON_BUILD_EMPTY_OBJECT = (SD_JSON_BUILD_EMPTY_OBJECT);
inline constexpr auto value_SD_JSON_BUILD_NULL = (SD_JSON_BUILD_NULL);
inline constexpr auto value_SD_LISTEN_FDS_START = (SD_LISTEN_FDS_START);
inline constexpr auto value_SD_MESSAGE_BACKTRACE = (SD_MESSAGE_BACKTRACE);
inline constexpr auto value_SD_MESSAGE_BACKTRACE_STR = (SD_MESSAGE_BACKTRACE_STR);
inline constexpr auto value_SD_MESSAGE_BATTERY_LOW_POWEROFF = (SD_MESSAGE_BATTERY_LOW_POWEROFF);
inline constexpr auto value_SD_MESSAGE_BATTERY_LOW_POWEROFF_STR = (SD_MESSAGE_BATTERY_LOW_POWEROFF_STR);
inline constexpr auto value_SD_MESSAGE_BATTERY_LOW_WARNING = (SD_MESSAGE_BATTERY_LOW_WARNING);
inline constexpr auto value_SD_MESSAGE_BATTERY_LOW_WARNING_STR = (SD_MESSAGE_BATTERY_LOW_WARNING_STR);
inline constexpr auto value_SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE = (SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE);
inline constexpr auto value_SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE_STR = (SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE_STR);
inline constexpr auto value_SD_MESSAGE_COREDUMP = (SD_MESSAGE_COREDUMP);
inline constexpr auto value_SD_MESSAGE_COREDUMP_STR = (SD_MESSAGE_COREDUMP_STR);
inline constexpr auto value_SD_MESSAGE_CORE_CAPABILITY_BOUNDING = (SD_MESSAGE_CORE_CAPABILITY_BOUNDING);
inline constexpr auto value_SD_MESSAGE_CORE_CAPABILITY_BOUNDING_STR = (SD_MESSAGE_CORE_CAPABILITY_BOUNDING_STR);
inline constexpr auto value_SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER = (SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER);
inline constexpr auto value_SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER_STR = (SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER_STR);
inline constexpr auto value_SD_MESSAGE_CORE_DISABLE_PRIVILEGES = (SD_MESSAGE_CORE_DISABLE_PRIVILEGES);
inline constexpr auto value_SD_MESSAGE_CORE_DISABLE_PRIVILEGES_STR = (SD_MESSAGE_CORE_DISABLE_PRIVILEGES_STR);
inline constexpr auto value_SD_MESSAGE_CORE_FD_SET_FAILED = (SD_MESSAGE_CORE_FD_SET_FAILED);
inline constexpr auto value_SD_MESSAGE_CORE_FD_SET_FAILED_STR = (SD_MESSAGE_CORE_FD_SET_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED = (SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED);
inline constexpr auto value_SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED_STR = (SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_CORE_MAINLOOP_FAILED = (SD_MESSAGE_CORE_MAINLOOP_FAILED);
inline constexpr auto value_SD_MESSAGE_CORE_MAINLOOP_FAILED_STR = (SD_MESSAGE_CORE_MAINLOOP_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_CORE_MANAGER_ALLOCATE = (SD_MESSAGE_CORE_MANAGER_ALLOCATE);
inline constexpr auto value_SD_MESSAGE_CORE_MANAGER_ALLOCATE_STR = (SD_MESSAGE_CORE_MANAGER_ALLOCATE_STR);
inline constexpr auto value_SD_MESSAGE_CORE_NO_XDGDIR_PATH = (SD_MESSAGE_CORE_NO_XDGDIR_PATH);
inline constexpr auto value_SD_MESSAGE_CORE_NO_XDGDIR_PATH_STR = (SD_MESSAGE_CORE_NO_XDGDIR_PATH_STR);
inline constexpr auto value_SD_MESSAGE_CORE_PID1_ENVIRONMENT = (SD_MESSAGE_CORE_PID1_ENVIRONMENT);
inline constexpr auto value_SD_MESSAGE_CORE_PID1_ENVIRONMENT_STR = (SD_MESSAGE_CORE_PID1_ENVIRONMENT_STR);
inline constexpr auto value_SD_MESSAGE_CORE_START_TARGET_FAILED = (SD_MESSAGE_CORE_START_TARGET_FAILED);
inline constexpr auto value_SD_MESSAGE_CORE_START_TARGET_FAILED_STR = (SD_MESSAGE_CORE_START_TARGET_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_COREDUMP_FAILED = (SD_MESSAGE_CRASH_COREDUMP_FAILED);
inline constexpr auto value_SD_MESSAGE_CRASH_COREDUMP_FAILED_STR = (SD_MESSAGE_CRASH_COREDUMP_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_COREDUMP_PID = (SD_MESSAGE_CRASH_COREDUMP_PID);
inline constexpr auto value_SD_MESSAGE_CRASH_COREDUMP_PID_STR = (SD_MESSAGE_CRASH_COREDUMP_PID_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_EXECLE_FAILED = (SD_MESSAGE_CRASH_EXECLE_FAILED);
inline constexpr auto value_SD_MESSAGE_CRASH_EXECLE_FAILED_STR = (SD_MESSAGE_CRASH_EXECLE_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_EXIT = (SD_MESSAGE_CRASH_EXIT);
inline constexpr auto value_SD_MESSAGE_CRASH_EXIT_STR = (SD_MESSAGE_CRASH_EXIT_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_FAILED = (SD_MESSAGE_CRASH_FAILED);
inline constexpr auto value_SD_MESSAGE_CRASH_FAILED_STR = (SD_MESSAGE_CRASH_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_FREEZE = (SD_MESSAGE_CRASH_FREEZE);
inline constexpr auto value_SD_MESSAGE_CRASH_FREEZE_STR = (SD_MESSAGE_CRASH_FREEZE_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_NO_COREDUMP = (SD_MESSAGE_CRASH_NO_COREDUMP);
inline constexpr auto value_SD_MESSAGE_CRASH_NO_COREDUMP_STR = (SD_MESSAGE_CRASH_NO_COREDUMP_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_NO_FORK = (SD_MESSAGE_CRASH_NO_FORK);
inline constexpr auto value_SD_MESSAGE_CRASH_NO_FORK_STR = (SD_MESSAGE_CRASH_NO_FORK_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_PROCESS_SIGNAL = (SD_MESSAGE_CRASH_PROCESS_SIGNAL);
inline constexpr auto value_SD_MESSAGE_CRASH_PROCESS_SIGNAL_STR = (SD_MESSAGE_CRASH_PROCESS_SIGNAL_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_SHELL_FORK_FAILED = (SD_MESSAGE_CRASH_SHELL_FORK_FAILED);
inline constexpr auto value_SD_MESSAGE_CRASH_SHELL_FORK_FAILED_STR = (SD_MESSAGE_CRASH_SHELL_FORK_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_SYSTEMD_SIGNAL = (SD_MESSAGE_CRASH_SYSTEMD_SIGNAL);
inline constexpr auto value_SD_MESSAGE_CRASH_SYSTEMD_SIGNAL_STR = (SD_MESSAGE_CRASH_SYSTEMD_SIGNAL_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_UNKNOWN_SIGNAL = (SD_MESSAGE_CRASH_UNKNOWN_SIGNAL);
inline constexpr auto value_SD_MESSAGE_CRASH_UNKNOWN_SIGNAL_STR = (SD_MESSAGE_CRASH_UNKNOWN_SIGNAL_STR);
inline constexpr auto value_SD_MESSAGE_CRASH_WAITPID_FAILED = (SD_MESSAGE_CRASH_WAITPID_FAILED);
inline constexpr auto value_SD_MESSAGE_CRASH_WAITPID_FAILED_STR = (SD_MESSAGE_CRASH_WAITPID_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE = (SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE);
inline constexpr auto value_SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE_STR = (SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE_STR);
inline constexpr auto value_SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE = (SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE);
inline constexpr auto value_SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE_STR = (SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE_STR);
inline constexpr auto value_SD_MESSAGE_DNSSEC_DOWNGRADE = (SD_MESSAGE_DNSSEC_DOWNGRADE);
inline constexpr auto value_SD_MESSAGE_DNSSEC_DOWNGRADE_STR = (SD_MESSAGE_DNSSEC_DOWNGRADE_STR);
inline constexpr auto value_SD_MESSAGE_DNSSEC_FAILURE = (SD_MESSAGE_DNSSEC_FAILURE);
inline constexpr auto value_SD_MESSAGE_DNSSEC_FAILURE_STR = (SD_MESSAGE_DNSSEC_FAILURE_STR);
inline constexpr auto value_SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED = (SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED);
inline constexpr auto value_SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED_STR = (SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED_STR);
inline constexpr auto value_SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION = (SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION);
inline constexpr auto value_SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION_STR = (SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION_STR);
inline constexpr auto value_SD_MESSAGE_FACTORY_RESET = (SD_MESSAGE_FACTORY_RESET);
inline constexpr auto value_SD_MESSAGE_FACTORY_RESET_STR = (SD_MESSAGE_FACTORY_RESET_STR);
inline constexpr auto value_SD_MESSAGE_FORWARD_SYSLOG_MISSED = (SD_MESSAGE_FORWARD_SYSLOG_MISSED);
inline constexpr auto value_SD_MESSAGE_FORWARD_SYSLOG_MISSED_STR = (SD_MESSAGE_FORWARD_SYSLOG_MISSED_STR);
inline constexpr auto value_SD_MESSAGE_HIBERNATE_KEY = (SD_MESSAGE_HIBERNATE_KEY);
inline constexpr auto value_SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS = (SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS);
inline constexpr auto value_SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS_STR = (SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS_STR);
inline constexpr auto value_SD_MESSAGE_HIBERNATE_KEY_STR = (SD_MESSAGE_HIBERNATE_KEY_STR);
inline constexpr auto value_SD_MESSAGE_INVALID_CONFIGURATION = (SD_MESSAGE_INVALID_CONFIGURATION);
inline constexpr auto value_SD_MESSAGE_INVALID_CONFIGURATION_STR = (SD_MESSAGE_INVALID_CONFIGURATION_STR);
inline constexpr auto value_SD_MESSAGE_JOURNAL_DROPPED = (SD_MESSAGE_JOURNAL_DROPPED);
inline constexpr auto value_SD_MESSAGE_JOURNAL_DROPPED_STR = (SD_MESSAGE_JOURNAL_DROPPED_STR);
inline constexpr auto value_SD_MESSAGE_JOURNAL_MISSED = (SD_MESSAGE_JOURNAL_MISSED);
inline constexpr auto value_SD_MESSAGE_JOURNAL_MISSED_STR = (SD_MESSAGE_JOURNAL_MISSED_STR);
inline constexpr auto value_SD_MESSAGE_JOURNAL_START = (SD_MESSAGE_JOURNAL_START);
inline constexpr auto value_SD_MESSAGE_JOURNAL_START_STR = (SD_MESSAGE_JOURNAL_START_STR);
inline constexpr auto value_SD_MESSAGE_JOURNAL_STOP = (SD_MESSAGE_JOURNAL_STOP);
inline constexpr auto value_SD_MESSAGE_JOURNAL_STOP_STR = (SD_MESSAGE_JOURNAL_STOP_STR);
inline constexpr auto value_SD_MESSAGE_JOURNAL_USAGE = (SD_MESSAGE_JOURNAL_USAGE);
inline constexpr auto value_SD_MESSAGE_JOURNAL_USAGE_STR = (SD_MESSAGE_JOURNAL_USAGE_STR);
inline constexpr auto value_SD_MESSAGE_LID_CLOSED = (SD_MESSAGE_LID_CLOSED);
inline constexpr auto value_SD_MESSAGE_LID_CLOSED_STR = (SD_MESSAGE_LID_CLOSED_STR);
inline constexpr auto value_SD_MESSAGE_LID_OPENED = (SD_MESSAGE_LID_OPENED);
inline constexpr auto value_SD_MESSAGE_LID_OPENED_STR = (SD_MESSAGE_LID_OPENED_STR);
inline constexpr auto value_SD_MESSAGE_MACHINE_START = (SD_MESSAGE_MACHINE_START);
inline constexpr auto value_SD_MESSAGE_MACHINE_START_STR = (SD_MESSAGE_MACHINE_START_STR);
inline constexpr auto value_SD_MESSAGE_MACHINE_STOP = (SD_MESSAGE_MACHINE_STOP);
inline constexpr auto value_SD_MESSAGE_MACHINE_STOP_STR = (SD_MESSAGE_MACHINE_STOP_STR);
inline constexpr auto value_SD_MESSAGE_MEMORY_TRIM = (SD_MESSAGE_MEMORY_TRIM);
inline constexpr auto value_SD_MESSAGE_MEMORY_TRIM_STR = (SD_MESSAGE_MEMORY_TRIM_STR);
inline constexpr auto value_SD_MESSAGE_MISSING_DEPENDENCY = (SD_MESSAGE_MISSING_DEPENDENCY);
inline constexpr auto value_SD_MESSAGE_MISSING_DEPENDENCY_STR = (SD_MESSAGE_MISSING_DEPENDENCY_STR);
inline constexpr auto value_SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE = (SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE);
inline constexpr auto value_SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE_STR = (SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE_STR);
inline constexpr auto value_SD_MESSAGE_NOBODY_USER_UNSUITABLE = (SD_MESSAGE_NOBODY_USER_UNSUITABLE);
inline constexpr auto value_SD_MESSAGE_NOBODY_USER_UNSUITABLE_STR = (SD_MESSAGE_NOBODY_USER_UNSUITABLE_STR);
inline constexpr auto value_SD_MESSAGE_NON_CANONICAL_MOUNT = (SD_MESSAGE_NON_CANONICAL_MOUNT);
inline constexpr auto value_SD_MESSAGE_NON_CANONICAL_MOUNT_STR = (SD_MESSAGE_NON_CANONICAL_MOUNT_STR);
inline constexpr auto value_SD_MESSAGE_OVERMOUNTING = (SD_MESSAGE_OVERMOUNTING);
inline constexpr auto value_SD_MESSAGE_OVERMOUNTING_STR = (SD_MESSAGE_OVERMOUNTING_STR);
inline constexpr auto value_SD_MESSAGE_PORTABLE_ATTACHED = (SD_MESSAGE_PORTABLE_ATTACHED);
inline constexpr auto value_SD_MESSAGE_PORTABLE_ATTACHED_STR = (SD_MESSAGE_PORTABLE_ATTACHED_STR);
inline constexpr auto value_SD_MESSAGE_PORTABLE_DETACHED = (SD_MESSAGE_PORTABLE_DETACHED);
inline constexpr auto value_SD_MESSAGE_PORTABLE_DETACHED_STR = (SD_MESSAGE_PORTABLE_DETACHED_STR);
inline constexpr auto value_SD_MESSAGE_POWER_KEY = (SD_MESSAGE_POWER_KEY);
inline constexpr auto value_SD_MESSAGE_POWER_KEY_LONG_PRESS = (SD_MESSAGE_POWER_KEY_LONG_PRESS);
inline constexpr auto value_SD_MESSAGE_POWER_KEY_LONG_PRESS_STR = (SD_MESSAGE_POWER_KEY_LONG_PRESS_STR);
inline constexpr auto value_SD_MESSAGE_POWER_KEY_STR = (SD_MESSAGE_POWER_KEY_STR);
inline constexpr auto value_SD_MESSAGE_REBOOT_KEY = (SD_MESSAGE_REBOOT_KEY);
inline constexpr auto value_SD_MESSAGE_REBOOT_KEY_LONG_PRESS = (SD_MESSAGE_REBOOT_KEY_LONG_PRESS);
inline constexpr auto value_SD_MESSAGE_REBOOT_KEY_LONG_PRESS_STR = (SD_MESSAGE_REBOOT_KEY_LONG_PRESS_STR);
inline constexpr auto value_SD_MESSAGE_REBOOT_KEY_STR = (SD_MESSAGE_REBOOT_KEY_STR);
inline constexpr auto value_SD_MESSAGE_SEAT_START = (SD_MESSAGE_SEAT_START);
inline constexpr auto value_SD_MESSAGE_SEAT_START_STR = (SD_MESSAGE_SEAT_START_STR);
inline constexpr auto value_SD_MESSAGE_SEAT_STOP = (SD_MESSAGE_SEAT_STOP);
inline constexpr auto value_SD_MESSAGE_SEAT_STOP_STR = (SD_MESSAGE_SEAT_STOP_STR);
inline constexpr auto value_SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS = (SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS);
inline constexpr auto value_SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS_STR = (SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS_STR);
inline constexpr auto value_SD_MESSAGE_SELINUX_FAILED = (SD_MESSAGE_SELINUX_FAILED);
inline constexpr auto value_SD_MESSAGE_SELINUX_FAILED_STR = (SD_MESSAGE_SELINUX_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_SESSION_START = (SD_MESSAGE_SESSION_START);
inline constexpr auto value_SD_MESSAGE_SESSION_START_STR = (SD_MESSAGE_SESSION_START_STR);
inline constexpr auto value_SD_MESSAGE_SESSION_STOP = (SD_MESSAGE_SESSION_STOP);
inline constexpr auto value_SD_MESSAGE_SESSION_STOP_STR = (SD_MESSAGE_SESSION_STOP_STR);
inline constexpr auto value_SD_MESSAGE_SHUTDOWN = (SD_MESSAGE_SHUTDOWN);
inline constexpr auto value_SD_MESSAGE_SHUTDOWN_CANCELED = (SD_MESSAGE_SHUTDOWN_CANCELED);
inline constexpr auto value_SD_MESSAGE_SHUTDOWN_CANCELED_STR = (SD_MESSAGE_SHUTDOWN_CANCELED_STR);
inline constexpr auto value_SD_MESSAGE_SHUTDOWN_ERROR = (SD_MESSAGE_SHUTDOWN_ERROR);
inline constexpr auto value_SD_MESSAGE_SHUTDOWN_ERROR_STR = (SD_MESSAGE_SHUTDOWN_ERROR_STR);
inline constexpr auto value_SD_MESSAGE_SHUTDOWN_SCHEDULED = (SD_MESSAGE_SHUTDOWN_SCHEDULED);
inline constexpr auto value_SD_MESSAGE_SHUTDOWN_SCHEDULED_STR = (SD_MESSAGE_SHUTDOWN_SCHEDULED_STR);
inline constexpr auto value_SD_MESSAGE_SHUTDOWN_STR = (SD_MESSAGE_SHUTDOWN_STR);
inline constexpr auto value_SD_MESSAGE_SLEEP_START = (SD_MESSAGE_SLEEP_START);
inline constexpr auto value_SD_MESSAGE_SLEEP_START_STR = (SD_MESSAGE_SLEEP_START_STR);
inline constexpr auto value_SD_MESSAGE_SLEEP_STOP = (SD_MESSAGE_SLEEP_STOP);
inline constexpr auto value_SD_MESSAGE_SLEEP_STOP_STR = (SD_MESSAGE_SLEEP_STOP_STR);
inline constexpr auto value_SD_MESSAGE_SMACK_FAILED_WRITE = (SD_MESSAGE_SMACK_FAILED_WRITE);
inline constexpr auto value_SD_MESSAGE_SMACK_FAILED_WRITE_STR = (SD_MESSAGE_SMACK_FAILED_WRITE_STR);
inline constexpr auto value_SD_MESSAGE_SPAWN_FAILED = (SD_MESSAGE_SPAWN_FAILED);
inline constexpr auto value_SD_MESSAGE_SPAWN_FAILED_STR = (SD_MESSAGE_SPAWN_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION = (SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION);
inline constexpr auto value_SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION_STR = (SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION_STR);
inline constexpr auto value_SD_MESSAGE_STARTUP_FINISHED = (SD_MESSAGE_STARTUP_FINISHED);
inline constexpr auto value_SD_MESSAGE_STARTUP_FINISHED_STR = (SD_MESSAGE_STARTUP_FINISHED_STR);
inline constexpr auto value_SD_MESSAGE_SUSPEND_KEY = (SD_MESSAGE_SUSPEND_KEY);
inline constexpr auto value_SD_MESSAGE_SUSPEND_KEY_LONG_PRESS = (SD_MESSAGE_SUSPEND_KEY_LONG_PRESS);
inline constexpr auto value_SD_MESSAGE_SUSPEND_KEY_LONG_PRESS_STR = (SD_MESSAGE_SUSPEND_KEY_LONG_PRESS_STR);
inline constexpr auto value_SD_MESSAGE_SUSPEND_KEY_STR = (SD_MESSAGE_SUSPEND_KEY_STR);
inline constexpr auto value_SD_MESSAGE_SYSCTL_CHANGED = (SD_MESSAGE_SYSCTL_CHANGED);
inline constexpr auto value_SD_MESSAGE_SYSCTL_CHANGED_STR = (SD_MESSAGE_SYSCTL_CHANGED_STR);
inline constexpr auto value_SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED = (SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED);
inline constexpr auto value_SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED_STR = (SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED_STR);
inline constexpr auto value_SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED = (SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED);
inline constexpr auto value_SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED_STR = (SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED_STR);
inline constexpr auto value_SD_MESSAGE_SYSTEM_DOCKED = (SD_MESSAGE_SYSTEM_DOCKED);
inline constexpr auto value_SD_MESSAGE_SYSTEM_DOCKED_STR = (SD_MESSAGE_SYSTEM_DOCKED_STR);
inline constexpr auto value_SD_MESSAGE_SYSTEM_UNDOCKED = (SD_MESSAGE_SYSTEM_UNDOCKED);
inline constexpr auto value_SD_MESSAGE_SYSTEM_UNDOCKED_STR = (SD_MESSAGE_SYSTEM_UNDOCKED_STR);
inline constexpr auto value_SD_MESSAGE_SYSV_GENERATOR_DEPRECATED = (SD_MESSAGE_SYSV_GENERATOR_DEPRECATED);
inline constexpr auto value_SD_MESSAGE_SYSV_GENERATOR_DEPRECATED_STR = (SD_MESSAGE_SYSV_GENERATOR_DEPRECATED_STR);
inline constexpr auto value_SD_MESSAGE_TAINTED = (SD_MESSAGE_TAINTED);
inline constexpr auto value_SD_MESSAGE_TAINTED_STR = (SD_MESSAGE_TAINTED_STR);
inline constexpr auto value_SD_MESSAGE_TIMEZONE_CHANGE = (SD_MESSAGE_TIMEZONE_CHANGE);
inline constexpr auto value_SD_MESSAGE_TIMEZONE_CHANGE_STR = (SD_MESSAGE_TIMEZONE_CHANGE_STR);
inline constexpr auto value_SD_MESSAGE_TIME_BUMP = (SD_MESSAGE_TIME_BUMP);
inline constexpr auto value_SD_MESSAGE_TIME_BUMP_STR = (SD_MESSAGE_TIME_BUMP_STR);
inline constexpr auto value_SD_MESSAGE_TIME_CHANGE = (SD_MESSAGE_TIME_CHANGE);
inline constexpr auto value_SD_MESSAGE_TIME_CHANGE_STR = (SD_MESSAGE_TIME_CHANGE_STR);
inline constexpr auto value_SD_MESSAGE_TIME_SYNC = (SD_MESSAGE_TIME_SYNC);
inline constexpr auto value_SD_MESSAGE_TIME_SYNC_STR = (SD_MESSAGE_TIME_SYNC_STR);
inline constexpr auto value_SD_MESSAGE_TPM2_CLEAR_REQUESTED = (SD_MESSAGE_TPM2_CLEAR_REQUESTED);
inline constexpr auto value_SD_MESSAGE_TPM2_CLEAR_REQUESTED_STR = (SD_MESSAGE_TPM2_CLEAR_REQUESTED_STR);
inline constexpr auto value_SD_MESSAGE_TPM_NVINDEX_EXHAUSTED = (SD_MESSAGE_TPM_NVINDEX_EXHAUSTED);
inline constexpr auto value_SD_MESSAGE_TPM_NVINDEX_EXHAUSTED_STR = (SD_MESSAGE_TPM_NVINDEX_EXHAUSTED_STR);
inline constexpr auto value_SD_MESSAGE_TPM_NVPCR_EXTEND = (SD_MESSAGE_TPM_NVPCR_EXTEND);
inline constexpr auto value_SD_MESSAGE_TPM_NVPCR_EXTEND_STR = (SD_MESSAGE_TPM_NVPCR_EXTEND_STR);
inline constexpr auto value_SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED = (SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED);
inline constexpr auto value_SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED_STR = (SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED_STR);
inline constexpr auto value_SD_MESSAGE_TPM_NVPCR_UNSUPPORTED = (SD_MESSAGE_TPM_NVPCR_UNSUPPORTED);
inline constexpr auto value_SD_MESSAGE_TPM_NVPCR_UNSUPPORTED_STR = (SD_MESSAGE_TPM_NVPCR_UNSUPPORTED_STR);
inline constexpr auto value_SD_MESSAGE_TPM_PCR_EXTEND = (SD_MESSAGE_TPM_PCR_EXTEND);
inline constexpr auto value_SD_MESSAGE_TPM_PCR_EXTEND_STR = (SD_MESSAGE_TPM_PCR_EXTEND_STR);
inline constexpr auto value_SD_MESSAGE_TRUNCATED_CORE = (SD_MESSAGE_TRUNCATED_CORE);
inline constexpr auto value_SD_MESSAGE_TRUNCATED_CORE_STR = (SD_MESSAGE_TRUNCATED_CORE_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_FAILED = (SD_MESSAGE_UNIT_FAILED);
inline constexpr auto value_SD_MESSAGE_UNIT_FAILED_STR = (SD_MESSAGE_UNIT_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_FAILURE_RESULT = (SD_MESSAGE_UNIT_FAILURE_RESULT);
inline constexpr auto value_SD_MESSAGE_UNIT_FAILURE_RESULT_STR = (SD_MESSAGE_UNIT_FAILURE_RESULT_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_OOMD_KILL = (SD_MESSAGE_UNIT_OOMD_KILL);
inline constexpr auto value_SD_MESSAGE_UNIT_OOMD_KILL_STR = (SD_MESSAGE_UNIT_OOMD_KILL_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_ORDERING_CYCLE = (SD_MESSAGE_UNIT_ORDERING_CYCLE);
inline constexpr auto value_SD_MESSAGE_UNIT_ORDERING_CYCLE_STR = (SD_MESSAGE_UNIT_ORDERING_CYCLE_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_OUT_OF_MEMORY = (SD_MESSAGE_UNIT_OUT_OF_MEMORY);
inline constexpr auto value_SD_MESSAGE_UNIT_OUT_OF_MEMORY_STR = (SD_MESSAGE_UNIT_OUT_OF_MEMORY_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_PROCESS_EXIT = (SD_MESSAGE_UNIT_PROCESS_EXIT);
inline constexpr auto value_SD_MESSAGE_UNIT_PROCESS_EXIT_STR = (SD_MESSAGE_UNIT_PROCESS_EXIT_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_RELOADED = (SD_MESSAGE_UNIT_RELOADED);
inline constexpr auto value_SD_MESSAGE_UNIT_RELOADED_STR = (SD_MESSAGE_UNIT_RELOADED_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_RELOADING = (SD_MESSAGE_UNIT_RELOADING);
inline constexpr auto value_SD_MESSAGE_UNIT_RELOADING_STR = (SD_MESSAGE_UNIT_RELOADING_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_RESOURCES = (SD_MESSAGE_UNIT_RESOURCES);
inline constexpr auto value_SD_MESSAGE_UNIT_RESOURCES_STR = (SD_MESSAGE_UNIT_RESOURCES_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_RESTART_SCHEDULED = (SD_MESSAGE_UNIT_RESTART_SCHEDULED);
inline constexpr auto value_SD_MESSAGE_UNIT_RESTART_SCHEDULED_STR = (SD_MESSAGE_UNIT_RESTART_SCHEDULED_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_SKIPPED = (SD_MESSAGE_UNIT_SKIPPED);
inline constexpr auto value_SD_MESSAGE_UNIT_SKIPPED_STR = (SD_MESSAGE_UNIT_SKIPPED_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_STARTED = (SD_MESSAGE_UNIT_STARTED);
inline constexpr auto value_SD_MESSAGE_UNIT_STARTED_STR = (SD_MESSAGE_UNIT_STARTED_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_STARTING = (SD_MESSAGE_UNIT_STARTING);
inline constexpr auto value_SD_MESSAGE_UNIT_STARTING_STR = (SD_MESSAGE_UNIT_STARTING_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_STOPPED = (SD_MESSAGE_UNIT_STOPPED);
inline constexpr auto value_SD_MESSAGE_UNIT_STOPPED_STR = (SD_MESSAGE_UNIT_STOPPED_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_STOPPING = (SD_MESSAGE_UNIT_STOPPING);
inline constexpr auto value_SD_MESSAGE_UNIT_STOPPING_STR = (SD_MESSAGE_UNIT_STOPPING_STR);
inline constexpr auto value_SD_MESSAGE_UNIT_SUCCESS = (SD_MESSAGE_UNIT_SUCCESS);
inline constexpr auto value_SD_MESSAGE_UNIT_SUCCESS_STR = (SD_MESSAGE_UNIT_SUCCESS_STR);
inline constexpr auto value_SD_MESSAGE_UNSAFE_USER_NAME = (SD_MESSAGE_UNSAFE_USER_NAME);
inline constexpr auto value_SD_MESSAGE_UNSAFE_USER_NAME_STR = (SD_MESSAGE_UNSAFE_USER_NAME_STR);
inline constexpr auto value_SD_MESSAGE_USER_STARTUP_FINISHED = (SD_MESSAGE_USER_STARTUP_FINISHED);
inline constexpr auto value_SD_MESSAGE_USER_STARTUP_FINISHED_STR = (SD_MESSAGE_USER_STARTUP_FINISHED_STR);
inline constexpr auto value_SD_MESSAGE_VALGRIND_HELPER_FORK = (SD_MESSAGE_VALGRIND_HELPER_FORK);
inline constexpr auto value_SD_MESSAGE_VALGRIND_HELPER_FORK_STR = (SD_MESSAGE_VALGRIND_HELPER_FORK_STR);
inline constexpr auto value_SD_MESSAGE_WATCHDOG_OPENED = (SD_MESSAGE_WATCHDOG_OPENED);
inline constexpr auto value_SD_MESSAGE_WATCHDOG_OPENED_STR = (SD_MESSAGE_WATCHDOG_OPENED_STR);
inline constexpr auto value_SD_MESSAGE_WATCHDOG_OPEN_FAILED = (SD_MESSAGE_WATCHDOG_OPEN_FAILED);
inline constexpr auto value_SD_MESSAGE_WATCHDOG_OPEN_FAILED_STR = (SD_MESSAGE_WATCHDOG_OPEN_FAILED_STR);
inline constexpr auto value_SD_MESSAGE_WATCHDOG_PING_FAILED = (SD_MESSAGE_WATCHDOG_PING_FAILED);
inline constexpr auto value_SD_MESSAGE_WATCHDOG_PING_FAILED_STR = (SD_MESSAGE_WATCHDOG_PING_FAILED_STR);
inline constexpr auto value_SD_NOTICE = (SD_NOTICE);
inline constexpr auto value_SD_VARLINK_ERROR_DISCONNECTED = (SD_VARLINK_ERROR_DISCONNECTED);
inline constexpr auto value_SD_VARLINK_ERROR_EXPECTED_MORE = (SD_VARLINK_ERROR_EXPECTED_MORE);
inline constexpr auto value_SD_VARLINK_ERROR_EXPECTED_UPGRADE = (SD_VARLINK_ERROR_EXPECTED_UPGRADE);
inline constexpr auto value_SD_VARLINK_ERROR_INTERACTIVE_AUTHENTICATION_REQUIRED = (SD_VARLINK_ERROR_INTERACTIVE_AUTHENTICATION_REQUIRED);
inline constexpr auto value_SD_VARLINK_ERROR_INTERFACE_NOT_FOUND = (SD_VARLINK_ERROR_INTERFACE_NOT_FOUND);
inline constexpr auto value_SD_VARLINK_ERROR_INVALID_PARAMETER = (SD_VARLINK_ERROR_INVALID_PARAMETER);
inline constexpr auto value_SD_VARLINK_ERROR_METHOD_NOT_FOUND = (SD_VARLINK_ERROR_METHOD_NOT_FOUND);
inline constexpr auto value_SD_VARLINK_ERROR_METHOD_NOT_IMPLEMENTED = (SD_VARLINK_ERROR_METHOD_NOT_IMPLEMENTED);
inline constexpr auto value_SD_VARLINK_ERROR_PERMISSION_DENIED = (SD_VARLINK_ERROR_PERMISSION_DENIED);
inline constexpr auto value_SD_VARLINK_ERROR_PROTOCOL = (SD_VARLINK_ERROR_PROTOCOL);
inline constexpr auto value_SD_VARLINK_ERROR_SYSTEM = (SD_VARLINK_ERROR_SYSTEM);
inline constexpr auto value_SD_VARLINK_ERROR_TIMEOUT = (SD_VARLINK_ERROR_TIMEOUT);
inline constexpr auto value_SD_VARLINK_SERVER_MODE_MKDIR_0755 = (SD_VARLINK_SERVER_MODE_MKDIR_0755);
inline constexpr auto value_SD_WARNING = (SD_WARNING);
inline constexpr auto value_sd_json_dispatch_int = (sd_json_dispatch_int);
inline constexpr auto value_sd_json_dispatch_uint = (sd_json_dispatch_uint);
}  // namespace mwrap_libsystemd_capture

#undef SD_ALERT
#undef SD_BUS_DEFAULT
#undef SD_BUS_DEFAULT_SYSTEM
#undef SD_BUS_DEFAULT_USER
#undef SD_BUS_ERROR_ACCESS_DENIED
#undef SD_BUS_ERROR_ADDRESS_IN_USE
#undef SD_BUS_ERROR_AUTH_FAILED
#undef SD_BUS_ERROR_BAD_ADDRESS
#undef SD_BUS_ERROR_DISCONNECTED
#undef SD_BUS_ERROR_FAILED
#undef SD_BUS_ERROR_FILE_EXISTS
#undef SD_BUS_ERROR_FILE_NOT_FOUND
#undef SD_BUS_ERROR_INCONSISTENT_MESSAGE
#undef SD_BUS_ERROR_INTERACTIVE_AUTHORIZATION_REQUIRED
#undef SD_BUS_ERROR_INVALID_ARGS
#undef SD_BUS_ERROR_INVALID_FILE_CONTENT
#undef SD_BUS_ERROR_INVALID_SIGNATURE
#undef SD_BUS_ERROR_IO_ERROR
#undef SD_BUS_ERROR_LIMITS_EXCEEDED
#undef SD_BUS_ERROR_MATCH_RULE_INVALID
#undef SD_BUS_ERROR_MATCH_RULE_NOT_FOUND
#undef SD_BUS_ERROR_NAME_HAS_NO_OWNER
#undef SD_BUS_ERROR_NOT_SUPPORTED
#undef SD_BUS_ERROR_NO_MEMORY
#undef SD_BUS_ERROR_NO_NETWORK
#undef SD_BUS_ERROR_NO_REPLY
#undef SD_BUS_ERROR_NO_SERVER
#undef SD_BUS_ERROR_NULL
#undef SD_BUS_ERROR_OBJECT_PATH_IN_USE
#undef SD_BUS_ERROR_PROPERTY_READ_ONLY
#undef SD_BUS_ERROR_SELINUX_SECURITY_CONTEXT_UNKNOWN
#undef SD_BUS_ERROR_SERVICE_UNKNOWN
#undef SD_BUS_ERROR_TIMED_OUT
#undef SD_BUS_ERROR_TIMEOUT
#undef SD_BUS_ERROR_UNIX_PROCESS_ID_UNKNOWN
#undef SD_BUS_ERROR_UNKNOWN_INTERFACE
#undef SD_BUS_ERROR_UNKNOWN_METHOD
#undef SD_BUS_ERROR_UNKNOWN_OBJECT
#undef SD_BUS_ERROR_UNKNOWN_PROPERTY
#undef SD_BUS_MAXIMUM_NAME_LENGTH
#undef SD_BUS_MAXIMUM_SIGNATURE_LENGTH
#undef SD_BUS_NO_ARGS
#undef SD_BUS_NO_RESULT
#undef SD_CRIT
#undef SD_DEBUG
#undef SD_ELF_NOTE_DLOPEN_PRIORITY_RECOMMENDED
#undef SD_ELF_NOTE_DLOPEN_PRIORITY_REQUIRED
#undef SD_ELF_NOTE_DLOPEN_PRIORITY_SUGGESTED
#undef SD_ELF_NOTE_DLOPEN_TYPE
#undef SD_ELF_NOTE_DLOPEN_VENDOR
#undef SD_EMERG
#undef SD_ERR
#undef SD_EVENT_DEFAULT
#undef SD_EVENT_SIGNAL_PROCMASK
#undef SD_GPT_ESP
#undef SD_GPT_ESP_STR
#undef SD_GPT_FLAG_GROWFS
#undef SD_GPT_FLAG_LEGACY_BIOS_BOOTABLE
#undef SD_GPT_FLAG_NO_AUTO
#undef SD_GPT_FLAG_NO_BLOCK_IO_PROTOCOL
#undef SD_GPT_FLAG_READ_ONLY
#undef SD_GPT_FLAG_REQUIRED_PARTITION
#undef SD_GPT_HOME
#undef SD_GPT_HOME_STR
#undef SD_GPT_LINUX_GENERIC
#undef SD_GPT_LINUX_GENERIC_STR
#undef SD_GPT_ROOT_ALPHA
#undef SD_GPT_ROOT_ALPHA_VERITY
#undef SD_GPT_ROOT_ALPHA_VERITY_SIG
#undef SD_GPT_ROOT_ARC
#undef SD_GPT_ROOT_ARC_VERITY
#undef SD_GPT_ROOT_ARC_VERITY_SIG
#undef SD_GPT_ROOT_ARM
#undef SD_GPT_ROOT_ARM64
#undef SD_GPT_ROOT_ARM64_VERITY
#undef SD_GPT_ROOT_ARM64_VERITY_SIG
#undef SD_GPT_ROOT_ARM_VERITY
#undef SD_GPT_ROOT_ARM_VERITY_SIG
#undef SD_GPT_ROOT_IA64
#undef SD_GPT_ROOT_IA64_VERITY
#undef SD_GPT_ROOT_IA64_VERITY_SIG
#undef SD_GPT_ROOT_LOONGARCH64
#undef SD_GPT_ROOT_LOONGARCH64_VERITY
#undef SD_GPT_ROOT_LOONGARCH64_VERITY_SIG
#undef SD_GPT_ROOT_MIPS
#undef SD_GPT_ROOT_MIPS64
#undef SD_GPT_ROOT_MIPS64_LE
#undef SD_GPT_ROOT_MIPS64_LE_VERITY
#undef SD_GPT_ROOT_MIPS64_LE_VERITY_SIG
#undef SD_GPT_ROOT_MIPS64_VERITY
#undef SD_GPT_ROOT_MIPS64_VERITY_SIG
#undef SD_GPT_ROOT_MIPS_LE
#undef SD_GPT_ROOT_MIPS_LE_VERITY
#undef SD_GPT_ROOT_MIPS_LE_VERITY_SIG
#undef SD_GPT_ROOT_MIPS_VERITY
#undef SD_GPT_ROOT_MIPS_VERITY_SIG
#undef SD_GPT_ROOT_NATIVE
#undef SD_GPT_ROOT_NATIVE_VERITY
#undef SD_GPT_ROOT_NATIVE_VERITY_SIG
#undef SD_GPT_ROOT_PARISC
#undef SD_GPT_ROOT_PARISC_VERITY
#undef SD_GPT_ROOT_PARISC_VERITY_SIG
#undef SD_GPT_ROOT_PPC
#undef SD_GPT_ROOT_PPC64
#undef SD_GPT_ROOT_PPC64_LE
#undef SD_GPT_ROOT_PPC64_LE_VERITY
#undef SD_GPT_ROOT_PPC64_LE_VERITY_SIG
#undef SD_GPT_ROOT_PPC64_VERITY
#undef SD_GPT_ROOT_PPC64_VERITY_SIG
#undef SD_GPT_ROOT_PPC_VERITY
#undef SD_GPT_ROOT_PPC_VERITY_SIG
#undef SD_GPT_ROOT_RISCV32
#undef SD_GPT_ROOT_RISCV32_VERITY
#undef SD_GPT_ROOT_RISCV32_VERITY_SIG
#undef SD_GPT_ROOT_RISCV64
#undef SD_GPT_ROOT_RISCV64_VERITY
#undef SD_GPT_ROOT_RISCV64_VERITY_SIG
#undef SD_GPT_ROOT_S390
#undef SD_GPT_ROOT_S390X
#undef SD_GPT_ROOT_S390X_VERITY
#undef SD_GPT_ROOT_S390X_VERITY_SIG
#undef SD_GPT_ROOT_S390_VERITY
#undef SD_GPT_ROOT_S390_VERITY_SIG
#undef SD_GPT_ROOT_SECONDARY
#undef SD_GPT_ROOT_SECONDARY_VERITY
#undef SD_GPT_ROOT_SECONDARY_VERITY_SIG
#undef SD_GPT_ROOT_TILEGX
#undef SD_GPT_ROOT_TILEGX_VERITY
#undef SD_GPT_ROOT_TILEGX_VERITY_SIG
#undef SD_GPT_ROOT_X86
#undef SD_GPT_ROOT_X86_64
#undef SD_GPT_ROOT_X86_64_VERITY
#undef SD_GPT_ROOT_X86_64_VERITY_SIG
#undef SD_GPT_ROOT_X86_VERITY
#undef SD_GPT_ROOT_X86_VERITY_SIG
#undef SD_GPT_SRV
#undef SD_GPT_SRV_STR
#undef SD_GPT_SWAP
#undef SD_GPT_SWAP_STR
#undef SD_GPT_TMP
#undef SD_GPT_TMP_STR
#undef SD_GPT_USER_HOME
#undef SD_GPT_USER_HOME_STR
#undef SD_GPT_USR_ALPHA
#undef SD_GPT_USR_ALPHA_VERITY
#undef SD_GPT_USR_ALPHA_VERITY_SIG
#undef SD_GPT_USR_ARC
#undef SD_GPT_USR_ARC_VERITY
#undef SD_GPT_USR_ARC_VERITY_SIG
#undef SD_GPT_USR_ARM
#undef SD_GPT_USR_ARM64
#undef SD_GPT_USR_ARM64_VERITY
#undef SD_GPT_USR_ARM64_VERITY_SIG
#undef SD_GPT_USR_ARM_VERITY
#undef SD_GPT_USR_ARM_VERITY_SIG
#undef SD_GPT_USR_IA64
#undef SD_GPT_USR_IA64_VERITY
#undef SD_GPT_USR_IA64_VERITY_SIG
#undef SD_GPT_USR_LOONGARCH64
#undef SD_GPT_USR_LOONGARCH64_VERITY
#undef SD_GPT_USR_LOONGARCH64_VERITY_SIG
#undef SD_GPT_USR_MIPS
#undef SD_GPT_USR_MIPS64
#undef SD_GPT_USR_MIPS64_LE
#undef SD_GPT_USR_MIPS64_LE_VERITY
#undef SD_GPT_USR_MIPS64_LE_VERITY_SIG
#undef SD_GPT_USR_MIPS64_VERITY
#undef SD_GPT_USR_MIPS64_VERITY_SIG
#undef SD_GPT_USR_MIPS_LE
#undef SD_GPT_USR_MIPS_LE_VERITY
#undef SD_GPT_USR_MIPS_LE_VERITY_SIG
#undef SD_GPT_USR_MIPS_VERITY
#undef SD_GPT_USR_MIPS_VERITY_SIG
#undef SD_GPT_USR_NATIVE
#undef SD_GPT_USR_NATIVE_VERITY
#undef SD_GPT_USR_NATIVE_VERITY_SIG
#undef SD_GPT_USR_PARISC
#undef SD_GPT_USR_PARISC_VERITY
#undef SD_GPT_USR_PARISC_VERITY_SIG
#undef SD_GPT_USR_PPC
#undef SD_GPT_USR_PPC64
#undef SD_GPT_USR_PPC64_LE
#undef SD_GPT_USR_PPC64_LE_VERITY
#undef SD_GPT_USR_PPC64_LE_VERITY_SIG
#undef SD_GPT_USR_PPC64_VERITY
#undef SD_GPT_USR_PPC64_VERITY_SIG
#undef SD_GPT_USR_PPC_VERITY
#undef SD_GPT_USR_PPC_VERITY_SIG
#undef SD_GPT_USR_RISCV32
#undef SD_GPT_USR_RISCV32_VERITY
#undef SD_GPT_USR_RISCV32_VERITY_SIG
#undef SD_GPT_USR_RISCV64
#undef SD_GPT_USR_RISCV64_VERITY
#undef SD_GPT_USR_RISCV64_VERITY_SIG
#undef SD_GPT_USR_S390
#undef SD_GPT_USR_S390X
#undef SD_GPT_USR_S390X_VERITY
#undef SD_GPT_USR_S390X_VERITY_SIG
#undef SD_GPT_USR_S390_VERITY
#undef SD_GPT_USR_S390_VERITY_SIG
#undef SD_GPT_USR_SECONDARY
#undef SD_GPT_USR_SECONDARY_VERITY
#undef SD_GPT_USR_SECONDARY_VERITY_SIG
#undef SD_GPT_USR_TILEGX
#undef SD_GPT_USR_TILEGX_VERITY
#undef SD_GPT_USR_TILEGX_VERITY_SIG
#undef SD_GPT_USR_X86
#undef SD_GPT_USR_X86_64
#undef SD_GPT_USR_X86_64_VERITY
#undef SD_GPT_USR_X86_64_VERITY_SIG
#undef SD_GPT_USR_X86_VERITY
#undef SD_GPT_USR_X86_VERITY_SIG
#undef SD_GPT_VAR
#undef SD_GPT_VAR_STR
#undef SD_GPT_XBOOTLDR
#undef SD_GPT_XBOOTLDR_STR
#undef SD_ID128_ALLF
#undef SD_ID128_FORMAT_STR
#undef SD_ID128_NULL
#undef SD_ID128_STRING_MAX
#undef SD_ID128_UUID_FORMAT_STR
#undef SD_ID128_UUID_STRING_MAX
#undef SD_INFO
#undef SD_JSON_BUILD_EMPTY_ARRAY
#undef SD_JSON_BUILD_EMPTY_OBJECT
#undef SD_JSON_BUILD_NULL
#undef SD_LISTEN_FDS_START
#undef SD_MESSAGE_BACKTRACE
#undef SD_MESSAGE_BACKTRACE_STR
#undef SD_MESSAGE_BATTERY_LOW_POWEROFF
#undef SD_MESSAGE_BATTERY_LOW_POWEROFF_STR
#undef SD_MESSAGE_BATTERY_LOW_WARNING
#undef SD_MESSAGE_BATTERY_LOW_WARNING_STR
#undef SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE
#undef SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE_STR
#undef SD_MESSAGE_COREDUMP
#undef SD_MESSAGE_COREDUMP_STR
#undef SD_MESSAGE_CORE_CAPABILITY_BOUNDING
#undef SD_MESSAGE_CORE_CAPABILITY_BOUNDING_STR
#undef SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER
#undef SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER_STR
#undef SD_MESSAGE_CORE_DISABLE_PRIVILEGES
#undef SD_MESSAGE_CORE_DISABLE_PRIVILEGES_STR
#undef SD_MESSAGE_CORE_FD_SET_FAILED
#undef SD_MESSAGE_CORE_FD_SET_FAILED_STR
#undef SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED
#undef SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED_STR
#undef SD_MESSAGE_CORE_MAINLOOP_FAILED
#undef SD_MESSAGE_CORE_MAINLOOP_FAILED_STR
#undef SD_MESSAGE_CORE_MANAGER_ALLOCATE
#undef SD_MESSAGE_CORE_MANAGER_ALLOCATE_STR
#undef SD_MESSAGE_CORE_NO_XDGDIR_PATH
#undef SD_MESSAGE_CORE_NO_XDGDIR_PATH_STR
#undef SD_MESSAGE_CORE_PID1_ENVIRONMENT
#undef SD_MESSAGE_CORE_PID1_ENVIRONMENT_STR
#undef SD_MESSAGE_CORE_START_TARGET_FAILED
#undef SD_MESSAGE_CORE_START_TARGET_FAILED_STR
#undef SD_MESSAGE_CRASH_COREDUMP_FAILED
#undef SD_MESSAGE_CRASH_COREDUMP_FAILED_STR
#undef SD_MESSAGE_CRASH_COREDUMP_PID
#undef SD_MESSAGE_CRASH_COREDUMP_PID_STR
#undef SD_MESSAGE_CRASH_EXECLE_FAILED
#undef SD_MESSAGE_CRASH_EXECLE_FAILED_STR
#undef SD_MESSAGE_CRASH_EXIT
#undef SD_MESSAGE_CRASH_EXIT_STR
#undef SD_MESSAGE_CRASH_FAILED
#undef SD_MESSAGE_CRASH_FAILED_STR
#undef SD_MESSAGE_CRASH_FREEZE
#undef SD_MESSAGE_CRASH_FREEZE_STR
#undef SD_MESSAGE_CRASH_NO_COREDUMP
#undef SD_MESSAGE_CRASH_NO_COREDUMP_STR
#undef SD_MESSAGE_CRASH_NO_FORK
#undef SD_MESSAGE_CRASH_NO_FORK_STR
#undef SD_MESSAGE_CRASH_PROCESS_SIGNAL
#undef SD_MESSAGE_CRASH_PROCESS_SIGNAL_STR
#undef SD_MESSAGE_CRASH_SHELL_FORK_FAILED
#undef SD_MESSAGE_CRASH_SHELL_FORK_FAILED_STR
#undef SD_MESSAGE_CRASH_SYSTEMD_SIGNAL
#undef SD_MESSAGE_CRASH_SYSTEMD_SIGNAL_STR
#undef SD_MESSAGE_CRASH_UNKNOWN_SIGNAL
#undef SD_MESSAGE_CRASH_UNKNOWN_SIGNAL_STR
#undef SD_MESSAGE_CRASH_WAITPID_FAILED
#undef SD_MESSAGE_CRASH_WAITPID_FAILED_STR
#undef SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE
#undef SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE_STR
#undef SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE
#undef SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE_STR
#undef SD_MESSAGE_DNSSEC_DOWNGRADE
#undef SD_MESSAGE_DNSSEC_DOWNGRADE_STR
#undef SD_MESSAGE_DNSSEC_FAILURE
#undef SD_MESSAGE_DNSSEC_FAILURE_STR
#undef SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED
#undef SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED_STR
#undef SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION
#undef SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION_STR
#undef SD_MESSAGE_FACTORY_RESET
#undef SD_MESSAGE_FACTORY_RESET_STR
#undef SD_MESSAGE_FORWARD_SYSLOG_MISSED
#undef SD_MESSAGE_FORWARD_SYSLOG_MISSED_STR
#undef SD_MESSAGE_HIBERNATE_KEY
#undef SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS
#undef SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS_STR
#undef SD_MESSAGE_HIBERNATE_KEY_STR
#undef SD_MESSAGE_INVALID_CONFIGURATION
#undef SD_MESSAGE_INVALID_CONFIGURATION_STR
#undef SD_MESSAGE_JOURNAL_DROPPED
#undef SD_MESSAGE_JOURNAL_DROPPED_STR
#undef SD_MESSAGE_JOURNAL_MISSED
#undef SD_MESSAGE_JOURNAL_MISSED_STR
#undef SD_MESSAGE_JOURNAL_START
#undef SD_MESSAGE_JOURNAL_START_STR
#undef SD_MESSAGE_JOURNAL_STOP
#undef SD_MESSAGE_JOURNAL_STOP_STR
#undef SD_MESSAGE_JOURNAL_USAGE
#undef SD_MESSAGE_JOURNAL_USAGE_STR
#undef SD_MESSAGE_LID_CLOSED
#undef SD_MESSAGE_LID_CLOSED_STR
#undef SD_MESSAGE_LID_OPENED
#undef SD_MESSAGE_LID_OPENED_STR
#undef SD_MESSAGE_MACHINE_START
#undef SD_MESSAGE_MACHINE_START_STR
#undef SD_MESSAGE_MACHINE_STOP
#undef SD_MESSAGE_MACHINE_STOP_STR
#undef SD_MESSAGE_MEMORY_TRIM
#undef SD_MESSAGE_MEMORY_TRIM_STR
#undef SD_MESSAGE_MISSING_DEPENDENCY
#undef SD_MESSAGE_MISSING_DEPENDENCY_STR
#undef SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE
#undef SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE_STR
#undef SD_MESSAGE_NOBODY_USER_UNSUITABLE
#undef SD_MESSAGE_NOBODY_USER_UNSUITABLE_STR
#undef SD_MESSAGE_NON_CANONICAL_MOUNT
#undef SD_MESSAGE_NON_CANONICAL_MOUNT_STR
#undef SD_MESSAGE_OVERMOUNTING
#undef SD_MESSAGE_OVERMOUNTING_STR
#undef SD_MESSAGE_PORTABLE_ATTACHED
#undef SD_MESSAGE_PORTABLE_ATTACHED_STR
#undef SD_MESSAGE_PORTABLE_DETACHED
#undef SD_MESSAGE_PORTABLE_DETACHED_STR
#undef SD_MESSAGE_POWER_KEY
#undef SD_MESSAGE_POWER_KEY_LONG_PRESS
#undef SD_MESSAGE_POWER_KEY_LONG_PRESS_STR
#undef SD_MESSAGE_POWER_KEY_STR
#undef SD_MESSAGE_REBOOT_KEY
#undef SD_MESSAGE_REBOOT_KEY_LONG_PRESS
#undef SD_MESSAGE_REBOOT_KEY_LONG_PRESS_STR
#undef SD_MESSAGE_REBOOT_KEY_STR
#undef SD_MESSAGE_SEAT_START
#undef SD_MESSAGE_SEAT_START_STR
#undef SD_MESSAGE_SEAT_STOP
#undef SD_MESSAGE_SEAT_STOP_STR
#undef SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS
#undef SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS_STR
#undef SD_MESSAGE_SELINUX_FAILED
#undef SD_MESSAGE_SELINUX_FAILED_STR
#undef SD_MESSAGE_SESSION_START
#undef SD_MESSAGE_SESSION_START_STR
#undef SD_MESSAGE_SESSION_STOP
#undef SD_MESSAGE_SESSION_STOP_STR
#undef SD_MESSAGE_SHUTDOWN
#undef SD_MESSAGE_SHUTDOWN_CANCELED
#undef SD_MESSAGE_SHUTDOWN_CANCELED_STR
#undef SD_MESSAGE_SHUTDOWN_ERROR
#undef SD_MESSAGE_SHUTDOWN_ERROR_STR
#undef SD_MESSAGE_SHUTDOWN_SCHEDULED
#undef SD_MESSAGE_SHUTDOWN_SCHEDULED_STR
#undef SD_MESSAGE_SHUTDOWN_STR
#undef SD_MESSAGE_SLEEP_START
#undef SD_MESSAGE_SLEEP_START_STR
#undef SD_MESSAGE_SLEEP_STOP
#undef SD_MESSAGE_SLEEP_STOP_STR
#undef SD_MESSAGE_SMACK_FAILED_WRITE
#undef SD_MESSAGE_SMACK_FAILED_WRITE_STR
#undef SD_MESSAGE_SPAWN_FAILED
#undef SD_MESSAGE_SPAWN_FAILED_STR
#undef SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION
#undef SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION_STR
#undef SD_MESSAGE_STARTUP_FINISHED
#undef SD_MESSAGE_STARTUP_FINISHED_STR
#undef SD_MESSAGE_SUSPEND_KEY
#undef SD_MESSAGE_SUSPEND_KEY_LONG_PRESS
#undef SD_MESSAGE_SUSPEND_KEY_LONG_PRESS_STR
#undef SD_MESSAGE_SUSPEND_KEY_STR
#undef SD_MESSAGE_SYSCTL_CHANGED
#undef SD_MESSAGE_SYSCTL_CHANGED_STR
#undef SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED
#undef SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED_STR
#undef SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED
#undef SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED_STR
#undef SD_MESSAGE_SYSTEM_DOCKED
#undef SD_MESSAGE_SYSTEM_DOCKED_STR
#undef SD_MESSAGE_SYSTEM_UNDOCKED
#undef SD_MESSAGE_SYSTEM_UNDOCKED_STR
#undef SD_MESSAGE_SYSV_GENERATOR_DEPRECATED
#undef SD_MESSAGE_SYSV_GENERATOR_DEPRECATED_STR
#undef SD_MESSAGE_TAINTED
#undef SD_MESSAGE_TAINTED_STR
#undef SD_MESSAGE_TIMEZONE_CHANGE
#undef SD_MESSAGE_TIMEZONE_CHANGE_STR
#undef SD_MESSAGE_TIME_BUMP
#undef SD_MESSAGE_TIME_BUMP_STR
#undef SD_MESSAGE_TIME_CHANGE
#undef SD_MESSAGE_TIME_CHANGE_STR
#undef SD_MESSAGE_TIME_SYNC
#undef SD_MESSAGE_TIME_SYNC_STR
#undef SD_MESSAGE_TPM2_CLEAR_REQUESTED
#undef SD_MESSAGE_TPM2_CLEAR_REQUESTED_STR
#undef SD_MESSAGE_TPM_NVINDEX_EXHAUSTED
#undef SD_MESSAGE_TPM_NVINDEX_EXHAUSTED_STR
#undef SD_MESSAGE_TPM_NVPCR_EXTEND
#undef SD_MESSAGE_TPM_NVPCR_EXTEND_STR
#undef SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED
#undef SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED_STR
#undef SD_MESSAGE_TPM_NVPCR_UNSUPPORTED
#undef SD_MESSAGE_TPM_NVPCR_UNSUPPORTED_STR
#undef SD_MESSAGE_TPM_PCR_EXTEND
#undef SD_MESSAGE_TPM_PCR_EXTEND_STR
#undef SD_MESSAGE_TRUNCATED_CORE
#undef SD_MESSAGE_TRUNCATED_CORE_STR
#undef SD_MESSAGE_UNIT_FAILED
#undef SD_MESSAGE_UNIT_FAILED_STR
#undef SD_MESSAGE_UNIT_FAILURE_RESULT
#undef SD_MESSAGE_UNIT_FAILURE_RESULT_STR
#undef SD_MESSAGE_UNIT_OOMD_KILL
#undef SD_MESSAGE_UNIT_OOMD_KILL_STR
#undef SD_MESSAGE_UNIT_ORDERING_CYCLE
#undef SD_MESSAGE_UNIT_ORDERING_CYCLE_STR
#undef SD_MESSAGE_UNIT_OUT_OF_MEMORY
#undef SD_MESSAGE_UNIT_OUT_OF_MEMORY_STR
#undef SD_MESSAGE_UNIT_PROCESS_EXIT
#undef SD_MESSAGE_UNIT_PROCESS_EXIT_STR
#undef SD_MESSAGE_UNIT_RELOADED
#undef SD_MESSAGE_UNIT_RELOADED_STR
#undef SD_MESSAGE_UNIT_RELOADING
#undef SD_MESSAGE_UNIT_RELOADING_STR
#undef SD_MESSAGE_UNIT_RESOURCES
#undef SD_MESSAGE_UNIT_RESOURCES_STR
#undef SD_MESSAGE_UNIT_RESTART_SCHEDULED
#undef SD_MESSAGE_UNIT_RESTART_SCHEDULED_STR
#undef SD_MESSAGE_UNIT_SKIPPED
#undef SD_MESSAGE_UNIT_SKIPPED_STR
#undef SD_MESSAGE_UNIT_STARTED
#undef SD_MESSAGE_UNIT_STARTED_STR
#undef SD_MESSAGE_UNIT_STARTING
#undef SD_MESSAGE_UNIT_STARTING_STR
#undef SD_MESSAGE_UNIT_STOPPED
#undef SD_MESSAGE_UNIT_STOPPED_STR
#undef SD_MESSAGE_UNIT_STOPPING
#undef SD_MESSAGE_UNIT_STOPPING_STR
#undef SD_MESSAGE_UNIT_SUCCESS
#undef SD_MESSAGE_UNIT_SUCCESS_STR
#undef SD_MESSAGE_UNSAFE_USER_NAME
#undef SD_MESSAGE_UNSAFE_USER_NAME_STR
#undef SD_MESSAGE_USER_STARTUP_FINISHED
#undef SD_MESSAGE_USER_STARTUP_FINISHED_STR
#undef SD_MESSAGE_VALGRIND_HELPER_FORK
#undef SD_MESSAGE_VALGRIND_HELPER_FORK_STR
#undef SD_MESSAGE_WATCHDOG_OPENED
#undef SD_MESSAGE_WATCHDOG_OPENED_STR
#undef SD_MESSAGE_WATCHDOG_OPEN_FAILED
#undef SD_MESSAGE_WATCHDOG_OPEN_FAILED_STR
#undef SD_MESSAGE_WATCHDOG_PING_FAILED
#undef SD_MESSAGE_WATCHDOG_PING_FAILED_STR
#undef SD_NOTICE
#undef SD_VARLINK_ERROR_DISCONNECTED
#undef SD_VARLINK_ERROR_EXPECTED_MORE
#undef SD_VARLINK_ERROR_EXPECTED_UPGRADE
#undef SD_VARLINK_ERROR_INTERACTIVE_AUTHENTICATION_REQUIRED
#undef SD_VARLINK_ERROR_INTERFACE_NOT_FOUND
#undef SD_VARLINK_ERROR_INVALID_PARAMETER
#undef SD_VARLINK_ERROR_METHOD_NOT_FOUND
#undef SD_VARLINK_ERROR_METHOD_NOT_IMPLEMENTED
#undef SD_VARLINK_ERROR_PERMISSION_DENIED
#undef SD_VARLINK_ERROR_PROTOCOL
#undef SD_VARLINK_ERROR_SYSTEM
#undef SD_VARLINK_ERROR_TIMEOUT
#undef SD_VARLINK_SERVER_MODE_MKDIR_0755
#undef SD_WARNING
#undef sd_json_dispatch_int
#undef sd_json_dispatch_uint

#undef sd_bus_error_has_names
#undef sd_id128_in_set

export module mcpplibs.mwrap.libsystemd.macros;

export namespace mcpplibs::mwrap::libsystemd::macros {
inline constexpr auto SD_ALERT = mwrap_libsystemd_capture::value_SD_ALERT;
inline ::sd_bus* const SD_BUS_DEFAULT = mwrap_libsystemd_capture::value_SD_BUS_DEFAULT;
inline ::sd_bus* const SD_BUS_DEFAULT_SYSTEM = mwrap_libsystemd_capture::value_SD_BUS_DEFAULT_SYSTEM;
inline ::sd_bus* const SD_BUS_DEFAULT_USER = mwrap_libsystemd_capture::value_SD_BUS_DEFAULT_USER;
inline constexpr auto SD_BUS_ERROR_ACCESS_DENIED = mwrap_libsystemd_capture::value_SD_BUS_ERROR_ACCESS_DENIED;
inline constexpr auto SD_BUS_ERROR_ADDRESS_IN_USE = mwrap_libsystemd_capture::value_SD_BUS_ERROR_ADDRESS_IN_USE;
inline constexpr auto SD_BUS_ERROR_AUTH_FAILED = mwrap_libsystemd_capture::value_SD_BUS_ERROR_AUTH_FAILED;
inline constexpr auto SD_BUS_ERROR_BAD_ADDRESS = mwrap_libsystemd_capture::value_SD_BUS_ERROR_BAD_ADDRESS;
inline constexpr auto SD_BUS_ERROR_DISCONNECTED = mwrap_libsystemd_capture::value_SD_BUS_ERROR_DISCONNECTED;
inline constexpr auto SD_BUS_ERROR_FAILED = mwrap_libsystemd_capture::value_SD_BUS_ERROR_FAILED;
inline constexpr auto SD_BUS_ERROR_FILE_EXISTS = mwrap_libsystemd_capture::value_SD_BUS_ERROR_FILE_EXISTS;
inline constexpr auto SD_BUS_ERROR_FILE_NOT_FOUND = mwrap_libsystemd_capture::value_SD_BUS_ERROR_FILE_NOT_FOUND;
inline constexpr auto SD_BUS_ERROR_INCONSISTENT_MESSAGE = mwrap_libsystemd_capture::value_SD_BUS_ERROR_INCONSISTENT_MESSAGE;
inline constexpr auto SD_BUS_ERROR_INTERACTIVE_AUTHORIZATION_REQUIRED = mwrap_libsystemd_capture::value_SD_BUS_ERROR_INTERACTIVE_AUTHORIZATION_REQUIRED;
inline constexpr auto SD_BUS_ERROR_INVALID_ARGS = mwrap_libsystemd_capture::value_SD_BUS_ERROR_INVALID_ARGS;
inline constexpr auto SD_BUS_ERROR_INVALID_FILE_CONTENT = mwrap_libsystemd_capture::value_SD_BUS_ERROR_INVALID_FILE_CONTENT;
inline constexpr auto SD_BUS_ERROR_INVALID_SIGNATURE = mwrap_libsystemd_capture::value_SD_BUS_ERROR_INVALID_SIGNATURE;
inline constexpr auto SD_BUS_ERROR_IO_ERROR = mwrap_libsystemd_capture::value_SD_BUS_ERROR_IO_ERROR;
inline constexpr auto SD_BUS_ERROR_LIMITS_EXCEEDED = mwrap_libsystemd_capture::value_SD_BUS_ERROR_LIMITS_EXCEEDED;
inline constexpr auto SD_BUS_ERROR_MATCH_RULE_INVALID = mwrap_libsystemd_capture::value_SD_BUS_ERROR_MATCH_RULE_INVALID;
inline constexpr auto SD_BUS_ERROR_MATCH_RULE_NOT_FOUND = mwrap_libsystemd_capture::value_SD_BUS_ERROR_MATCH_RULE_NOT_FOUND;
inline constexpr auto SD_BUS_ERROR_NAME_HAS_NO_OWNER = mwrap_libsystemd_capture::value_SD_BUS_ERROR_NAME_HAS_NO_OWNER;
inline constexpr auto SD_BUS_ERROR_NOT_SUPPORTED = mwrap_libsystemd_capture::value_SD_BUS_ERROR_NOT_SUPPORTED;
inline constexpr auto SD_BUS_ERROR_NO_MEMORY = mwrap_libsystemd_capture::value_SD_BUS_ERROR_NO_MEMORY;
inline constexpr auto SD_BUS_ERROR_NO_NETWORK = mwrap_libsystemd_capture::value_SD_BUS_ERROR_NO_NETWORK;
inline constexpr auto SD_BUS_ERROR_NO_REPLY = mwrap_libsystemd_capture::value_SD_BUS_ERROR_NO_REPLY;
inline constexpr auto SD_BUS_ERROR_NO_SERVER = mwrap_libsystemd_capture::value_SD_BUS_ERROR_NO_SERVER;
inline constexpr auto SD_BUS_ERROR_NULL = mwrap_libsystemd_capture::value_SD_BUS_ERROR_NULL;
inline constexpr auto SD_BUS_ERROR_OBJECT_PATH_IN_USE = mwrap_libsystemd_capture::value_SD_BUS_ERROR_OBJECT_PATH_IN_USE;
inline constexpr auto SD_BUS_ERROR_PROPERTY_READ_ONLY = mwrap_libsystemd_capture::value_SD_BUS_ERROR_PROPERTY_READ_ONLY;
inline constexpr auto SD_BUS_ERROR_SELINUX_SECURITY_CONTEXT_UNKNOWN = mwrap_libsystemd_capture::value_SD_BUS_ERROR_SELINUX_SECURITY_CONTEXT_UNKNOWN;
inline constexpr auto SD_BUS_ERROR_SERVICE_UNKNOWN = mwrap_libsystemd_capture::value_SD_BUS_ERROR_SERVICE_UNKNOWN;
inline constexpr auto SD_BUS_ERROR_TIMED_OUT = mwrap_libsystemd_capture::value_SD_BUS_ERROR_TIMED_OUT;
inline constexpr auto SD_BUS_ERROR_TIMEOUT = mwrap_libsystemd_capture::value_SD_BUS_ERROR_TIMEOUT;
inline constexpr auto SD_BUS_ERROR_UNIX_PROCESS_ID_UNKNOWN = mwrap_libsystemd_capture::value_SD_BUS_ERROR_UNIX_PROCESS_ID_UNKNOWN;
inline constexpr auto SD_BUS_ERROR_UNKNOWN_INTERFACE = mwrap_libsystemd_capture::value_SD_BUS_ERROR_UNKNOWN_INTERFACE;
inline constexpr auto SD_BUS_ERROR_UNKNOWN_METHOD = mwrap_libsystemd_capture::value_SD_BUS_ERROR_UNKNOWN_METHOD;
inline constexpr auto SD_BUS_ERROR_UNKNOWN_OBJECT = mwrap_libsystemd_capture::value_SD_BUS_ERROR_UNKNOWN_OBJECT;
inline constexpr auto SD_BUS_ERROR_UNKNOWN_PROPERTY = mwrap_libsystemd_capture::value_SD_BUS_ERROR_UNKNOWN_PROPERTY;
inline constexpr auto SD_BUS_MAXIMUM_NAME_LENGTH = mwrap_libsystemd_capture::value_SD_BUS_MAXIMUM_NAME_LENGTH;
inline constexpr auto SD_BUS_MAXIMUM_SIGNATURE_LENGTH = mwrap_libsystemd_capture::value_SD_BUS_MAXIMUM_SIGNATURE_LENGTH;
inline constexpr auto SD_BUS_NO_ARGS = mwrap_libsystemd_capture::value_SD_BUS_NO_ARGS;
inline constexpr auto SD_BUS_NO_RESULT = mwrap_libsystemd_capture::value_SD_BUS_NO_RESULT;
inline constexpr auto SD_CRIT = mwrap_libsystemd_capture::value_SD_CRIT;
inline constexpr auto SD_DEBUG = mwrap_libsystemd_capture::value_SD_DEBUG;
inline constexpr auto SD_ELF_NOTE_DLOPEN_PRIORITY_RECOMMENDED = mwrap_libsystemd_capture::value_SD_ELF_NOTE_DLOPEN_PRIORITY_RECOMMENDED;
inline constexpr auto SD_ELF_NOTE_DLOPEN_PRIORITY_REQUIRED = mwrap_libsystemd_capture::value_SD_ELF_NOTE_DLOPEN_PRIORITY_REQUIRED;
inline constexpr auto SD_ELF_NOTE_DLOPEN_PRIORITY_SUGGESTED = mwrap_libsystemd_capture::value_SD_ELF_NOTE_DLOPEN_PRIORITY_SUGGESTED;
inline constexpr auto SD_ELF_NOTE_DLOPEN_TYPE = mwrap_libsystemd_capture::value_SD_ELF_NOTE_DLOPEN_TYPE;
inline constexpr auto SD_ELF_NOTE_DLOPEN_VENDOR = mwrap_libsystemd_capture::value_SD_ELF_NOTE_DLOPEN_VENDOR;
inline constexpr auto SD_EMERG = mwrap_libsystemd_capture::value_SD_EMERG;
inline constexpr auto SD_ERR = mwrap_libsystemd_capture::value_SD_ERR;
inline ::sd_event* const SD_EVENT_DEFAULT = mwrap_libsystemd_capture::value_SD_EVENT_DEFAULT;
inline constexpr auto SD_EVENT_SIGNAL_PROCMASK = mwrap_libsystemd_capture::value_SD_EVENT_SIGNAL_PROCMASK;
inline constexpr auto SD_GPT_ESP = mwrap_libsystemd_capture::value_SD_GPT_ESP;
inline constexpr auto SD_GPT_ESP_STR = mwrap_libsystemd_capture::value_SD_GPT_ESP_STR;
inline constexpr auto SD_GPT_FLAG_GROWFS = mwrap_libsystemd_capture::value_SD_GPT_FLAG_GROWFS;
inline constexpr auto SD_GPT_FLAG_LEGACY_BIOS_BOOTABLE = mwrap_libsystemd_capture::value_SD_GPT_FLAG_LEGACY_BIOS_BOOTABLE;
inline constexpr auto SD_GPT_FLAG_NO_AUTO = mwrap_libsystemd_capture::value_SD_GPT_FLAG_NO_AUTO;
inline constexpr auto SD_GPT_FLAG_NO_BLOCK_IO_PROTOCOL = mwrap_libsystemd_capture::value_SD_GPT_FLAG_NO_BLOCK_IO_PROTOCOL;
inline constexpr auto SD_GPT_FLAG_READ_ONLY = mwrap_libsystemd_capture::value_SD_GPT_FLAG_READ_ONLY;
inline constexpr auto SD_GPT_FLAG_REQUIRED_PARTITION = mwrap_libsystemd_capture::value_SD_GPT_FLAG_REQUIRED_PARTITION;
inline constexpr auto SD_GPT_HOME = mwrap_libsystemd_capture::value_SD_GPT_HOME;
inline constexpr auto SD_GPT_HOME_STR = mwrap_libsystemd_capture::value_SD_GPT_HOME_STR;
inline constexpr auto SD_GPT_LINUX_GENERIC = mwrap_libsystemd_capture::value_SD_GPT_LINUX_GENERIC;
inline constexpr auto SD_GPT_LINUX_GENERIC_STR = mwrap_libsystemd_capture::value_SD_GPT_LINUX_GENERIC_STR;
inline constexpr auto SD_GPT_ROOT_ALPHA = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ALPHA;
inline constexpr auto SD_GPT_ROOT_ALPHA_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ALPHA_VERITY;
inline constexpr auto SD_GPT_ROOT_ALPHA_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ALPHA_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_ARC = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARC;
inline constexpr auto SD_GPT_ROOT_ARC_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARC_VERITY;
inline constexpr auto SD_GPT_ROOT_ARC_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARC_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_ARM = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARM;
inline constexpr auto SD_GPT_ROOT_ARM64 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARM64;
inline constexpr auto SD_GPT_ROOT_ARM64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARM64_VERITY;
inline constexpr auto SD_GPT_ROOT_ARM64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARM64_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_ARM_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARM_VERITY;
inline constexpr auto SD_GPT_ROOT_ARM_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_ARM_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_IA64 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_IA64;
inline constexpr auto SD_GPT_ROOT_IA64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_IA64_VERITY;
inline constexpr auto SD_GPT_ROOT_IA64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_IA64_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_LOONGARCH64 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_LOONGARCH64;
inline constexpr auto SD_GPT_ROOT_LOONGARCH64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_LOONGARCH64_VERITY;
inline constexpr auto SD_GPT_ROOT_LOONGARCH64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_LOONGARCH64_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_MIPS = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS;
inline constexpr auto SD_GPT_ROOT_MIPS64 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS64;
inline constexpr auto SD_GPT_ROOT_MIPS64_LE = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS64_LE;
inline constexpr auto SD_GPT_ROOT_MIPS64_LE_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS64_LE_VERITY;
inline constexpr auto SD_GPT_ROOT_MIPS64_LE_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS64_LE_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_MIPS64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS64_VERITY;
inline constexpr auto SD_GPT_ROOT_MIPS64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS64_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_MIPS_LE = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS_LE;
inline constexpr auto SD_GPT_ROOT_MIPS_LE_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS_LE_VERITY;
inline constexpr auto SD_GPT_ROOT_MIPS_LE_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS_LE_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_MIPS_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS_VERITY;
inline constexpr auto SD_GPT_ROOT_MIPS_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_MIPS_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_NATIVE = mwrap_libsystemd_capture::value_SD_GPT_ROOT_NATIVE;
inline constexpr auto SD_GPT_ROOT_NATIVE_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_NATIVE_VERITY;
inline constexpr auto SD_GPT_ROOT_NATIVE_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_NATIVE_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_PARISC = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PARISC;
inline constexpr auto SD_GPT_ROOT_PARISC_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PARISC_VERITY;
inline constexpr auto SD_GPT_ROOT_PARISC_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PARISC_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_PPC = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC;
inline constexpr auto SD_GPT_ROOT_PPC64 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC64;
inline constexpr auto SD_GPT_ROOT_PPC64_LE = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC64_LE;
inline constexpr auto SD_GPT_ROOT_PPC64_LE_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC64_LE_VERITY;
inline constexpr auto SD_GPT_ROOT_PPC64_LE_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC64_LE_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_PPC64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC64_VERITY;
inline constexpr auto SD_GPT_ROOT_PPC64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC64_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_PPC_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC_VERITY;
inline constexpr auto SD_GPT_ROOT_PPC_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_PPC_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_RISCV32 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_RISCV32;
inline constexpr auto SD_GPT_ROOT_RISCV32_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_RISCV32_VERITY;
inline constexpr auto SD_GPT_ROOT_RISCV32_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_RISCV32_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_RISCV64 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_RISCV64;
inline constexpr auto SD_GPT_ROOT_RISCV64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_RISCV64_VERITY;
inline constexpr auto SD_GPT_ROOT_RISCV64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_RISCV64_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_S390 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_S390;
inline constexpr auto SD_GPT_ROOT_S390X = mwrap_libsystemd_capture::value_SD_GPT_ROOT_S390X;
inline constexpr auto SD_GPT_ROOT_S390X_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_S390X_VERITY;
inline constexpr auto SD_GPT_ROOT_S390X_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_S390X_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_S390_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_S390_VERITY;
inline constexpr auto SD_GPT_ROOT_S390_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_S390_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_SECONDARY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_SECONDARY;
inline constexpr auto SD_GPT_ROOT_SECONDARY_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_SECONDARY_VERITY;
inline constexpr auto SD_GPT_ROOT_SECONDARY_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_SECONDARY_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_TILEGX = mwrap_libsystemd_capture::value_SD_GPT_ROOT_TILEGX;
inline constexpr auto SD_GPT_ROOT_TILEGX_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_TILEGX_VERITY;
inline constexpr auto SD_GPT_ROOT_TILEGX_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_TILEGX_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_X86 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_X86;
inline constexpr auto SD_GPT_ROOT_X86_64 = mwrap_libsystemd_capture::value_SD_GPT_ROOT_X86_64;
inline constexpr auto SD_GPT_ROOT_X86_64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_X86_64_VERITY;
inline constexpr auto SD_GPT_ROOT_X86_64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_X86_64_VERITY_SIG;
inline constexpr auto SD_GPT_ROOT_X86_VERITY = mwrap_libsystemd_capture::value_SD_GPT_ROOT_X86_VERITY;
inline constexpr auto SD_GPT_ROOT_X86_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_ROOT_X86_VERITY_SIG;
inline constexpr auto SD_GPT_SRV = mwrap_libsystemd_capture::value_SD_GPT_SRV;
inline constexpr auto SD_GPT_SRV_STR = mwrap_libsystemd_capture::value_SD_GPT_SRV_STR;
inline constexpr auto SD_GPT_SWAP = mwrap_libsystemd_capture::value_SD_GPT_SWAP;
inline constexpr auto SD_GPT_SWAP_STR = mwrap_libsystemd_capture::value_SD_GPT_SWAP_STR;
inline constexpr auto SD_GPT_TMP = mwrap_libsystemd_capture::value_SD_GPT_TMP;
inline constexpr auto SD_GPT_TMP_STR = mwrap_libsystemd_capture::value_SD_GPT_TMP_STR;
inline constexpr auto SD_GPT_USER_HOME = mwrap_libsystemd_capture::value_SD_GPT_USER_HOME;
inline constexpr auto SD_GPT_USER_HOME_STR = mwrap_libsystemd_capture::value_SD_GPT_USER_HOME_STR;
inline constexpr auto SD_GPT_USR_ALPHA = mwrap_libsystemd_capture::value_SD_GPT_USR_ALPHA;
inline constexpr auto SD_GPT_USR_ALPHA_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_ALPHA_VERITY;
inline constexpr auto SD_GPT_USR_ALPHA_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_ALPHA_VERITY_SIG;
inline constexpr auto SD_GPT_USR_ARC = mwrap_libsystemd_capture::value_SD_GPT_USR_ARC;
inline constexpr auto SD_GPT_USR_ARC_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_ARC_VERITY;
inline constexpr auto SD_GPT_USR_ARC_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_ARC_VERITY_SIG;
inline constexpr auto SD_GPT_USR_ARM = mwrap_libsystemd_capture::value_SD_GPT_USR_ARM;
inline constexpr auto SD_GPT_USR_ARM64 = mwrap_libsystemd_capture::value_SD_GPT_USR_ARM64;
inline constexpr auto SD_GPT_USR_ARM64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_ARM64_VERITY;
inline constexpr auto SD_GPT_USR_ARM64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_ARM64_VERITY_SIG;
inline constexpr auto SD_GPT_USR_ARM_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_ARM_VERITY;
inline constexpr auto SD_GPT_USR_ARM_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_ARM_VERITY_SIG;
inline constexpr auto SD_GPT_USR_IA64 = mwrap_libsystemd_capture::value_SD_GPT_USR_IA64;
inline constexpr auto SD_GPT_USR_IA64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_IA64_VERITY;
inline constexpr auto SD_GPT_USR_IA64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_IA64_VERITY_SIG;
inline constexpr auto SD_GPT_USR_LOONGARCH64 = mwrap_libsystemd_capture::value_SD_GPT_USR_LOONGARCH64;
inline constexpr auto SD_GPT_USR_LOONGARCH64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_LOONGARCH64_VERITY;
inline constexpr auto SD_GPT_USR_LOONGARCH64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_LOONGARCH64_VERITY_SIG;
inline constexpr auto SD_GPT_USR_MIPS = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS;
inline constexpr auto SD_GPT_USR_MIPS64 = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS64;
inline constexpr auto SD_GPT_USR_MIPS64_LE = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS64_LE;
inline constexpr auto SD_GPT_USR_MIPS64_LE_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS64_LE_VERITY;
inline constexpr auto SD_GPT_USR_MIPS64_LE_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS64_LE_VERITY_SIG;
inline constexpr auto SD_GPT_USR_MIPS64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS64_VERITY;
inline constexpr auto SD_GPT_USR_MIPS64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS64_VERITY_SIG;
inline constexpr auto SD_GPT_USR_MIPS_LE = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS_LE;
inline constexpr auto SD_GPT_USR_MIPS_LE_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS_LE_VERITY;
inline constexpr auto SD_GPT_USR_MIPS_LE_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS_LE_VERITY_SIG;
inline constexpr auto SD_GPT_USR_MIPS_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS_VERITY;
inline constexpr auto SD_GPT_USR_MIPS_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_MIPS_VERITY_SIG;
inline constexpr auto SD_GPT_USR_NATIVE = mwrap_libsystemd_capture::value_SD_GPT_USR_NATIVE;
inline constexpr auto SD_GPT_USR_NATIVE_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_NATIVE_VERITY;
inline constexpr auto SD_GPT_USR_NATIVE_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_NATIVE_VERITY_SIG;
inline constexpr auto SD_GPT_USR_PARISC = mwrap_libsystemd_capture::value_SD_GPT_USR_PARISC;
inline constexpr auto SD_GPT_USR_PARISC_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_PARISC_VERITY;
inline constexpr auto SD_GPT_USR_PARISC_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_PARISC_VERITY_SIG;
inline constexpr auto SD_GPT_USR_PPC = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC;
inline constexpr auto SD_GPT_USR_PPC64 = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC64;
inline constexpr auto SD_GPT_USR_PPC64_LE = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC64_LE;
inline constexpr auto SD_GPT_USR_PPC64_LE_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC64_LE_VERITY;
inline constexpr auto SD_GPT_USR_PPC64_LE_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC64_LE_VERITY_SIG;
inline constexpr auto SD_GPT_USR_PPC64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC64_VERITY;
inline constexpr auto SD_GPT_USR_PPC64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC64_VERITY_SIG;
inline constexpr auto SD_GPT_USR_PPC_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC_VERITY;
inline constexpr auto SD_GPT_USR_PPC_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_PPC_VERITY_SIG;
inline constexpr auto SD_GPT_USR_RISCV32 = mwrap_libsystemd_capture::value_SD_GPT_USR_RISCV32;
inline constexpr auto SD_GPT_USR_RISCV32_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_RISCV32_VERITY;
inline constexpr auto SD_GPT_USR_RISCV32_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_RISCV32_VERITY_SIG;
inline constexpr auto SD_GPT_USR_RISCV64 = mwrap_libsystemd_capture::value_SD_GPT_USR_RISCV64;
inline constexpr auto SD_GPT_USR_RISCV64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_RISCV64_VERITY;
inline constexpr auto SD_GPT_USR_RISCV64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_RISCV64_VERITY_SIG;
inline constexpr auto SD_GPT_USR_S390 = mwrap_libsystemd_capture::value_SD_GPT_USR_S390;
inline constexpr auto SD_GPT_USR_S390X = mwrap_libsystemd_capture::value_SD_GPT_USR_S390X;
inline constexpr auto SD_GPT_USR_S390X_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_S390X_VERITY;
inline constexpr auto SD_GPT_USR_S390X_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_S390X_VERITY_SIG;
inline constexpr auto SD_GPT_USR_S390_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_S390_VERITY;
inline constexpr auto SD_GPT_USR_S390_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_S390_VERITY_SIG;
inline constexpr auto SD_GPT_USR_SECONDARY = mwrap_libsystemd_capture::value_SD_GPT_USR_SECONDARY;
inline constexpr auto SD_GPT_USR_SECONDARY_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_SECONDARY_VERITY;
inline constexpr auto SD_GPT_USR_SECONDARY_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_SECONDARY_VERITY_SIG;
inline constexpr auto SD_GPT_USR_TILEGX = mwrap_libsystemd_capture::value_SD_GPT_USR_TILEGX;
inline constexpr auto SD_GPT_USR_TILEGX_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_TILEGX_VERITY;
inline constexpr auto SD_GPT_USR_TILEGX_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_TILEGX_VERITY_SIG;
inline constexpr auto SD_GPT_USR_X86 = mwrap_libsystemd_capture::value_SD_GPT_USR_X86;
inline constexpr auto SD_GPT_USR_X86_64 = mwrap_libsystemd_capture::value_SD_GPT_USR_X86_64;
inline constexpr auto SD_GPT_USR_X86_64_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_X86_64_VERITY;
inline constexpr auto SD_GPT_USR_X86_64_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_X86_64_VERITY_SIG;
inline constexpr auto SD_GPT_USR_X86_VERITY = mwrap_libsystemd_capture::value_SD_GPT_USR_X86_VERITY;
inline constexpr auto SD_GPT_USR_X86_VERITY_SIG = mwrap_libsystemd_capture::value_SD_GPT_USR_X86_VERITY_SIG;
inline constexpr auto SD_GPT_VAR = mwrap_libsystemd_capture::value_SD_GPT_VAR;
inline constexpr auto SD_GPT_VAR_STR = mwrap_libsystemd_capture::value_SD_GPT_VAR_STR;
inline constexpr auto SD_GPT_XBOOTLDR = mwrap_libsystemd_capture::value_SD_GPT_XBOOTLDR;
inline constexpr auto SD_GPT_XBOOTLDR_STR = mwrap_libsystemd_capture::value_SD_GPT_XBOOTLDR_STR;
inline constexpr auto SD_ID128_ALLF = mwrap_libsystemd_capture::value_SD_ID128_ALLF;
inline constexpr auto SD_ID128_FORMAT_STR = mwrap_libsystemd_capture::value_SD_ID128_FORMAT_STR;
inline constexpr auto SD_ID128_NULL = mwrap_libsystemd_capture::value_SD_ID128_NULL;
inline constexpr auto SD_ID128_STRING_MAX = mwrap_libsystemd_capture::value_SD_ID128_STRING_MAX;
inline constexpr auto SD_ID128_UUID_FORMAT_STR = mwrap_libsystemd_capture::value_SD_ID128_UUID_FORMAT_STR;
inline constexpr auto SD_ID128_UUID_STRING_MAX = mwrap_libsystemd_capture::value_SD_ID128_UUID_STRING_MAX;
inline constexpr auto SD_INFO = mwrap_libsystemd_capture::value_SD_INFO;
inline constexpr auto SD_JSON_BUILD_EMPTY_ARRAY = mwrap_libsystemd_capture::value_SD_JSON_BUILD_EMPTY_ARRAY;
inline constexpr auto SD_JSON_BUILD_EMPTY_OBJECT = mwrap_libsystemd_capture::value_SD_JSON_BUILD_EMPTY_OBJECT;
inline constexpr auto SD_JSON_BUILD_NULL = mwrap_libsystemd_capture::value_SD_JSON_BUILD_NULL;
inline constexpr auto SD_LISTEN_FDS_START = mwrap_libsystemd_capture::value_SD_LISTEN_FDS_START;
inline constexpr auto SD_MESSAGE_BACKTRACE = mwrap_libsystemd_capture::value_SD_MESSAGE_BACKTRACE;
inline constexpr auto SD_MESSAGE_BACKTRACE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_BACKTRACE_STR;
inline constexpr auto SD_MESSAGE_BATTERY_LOW_POWEROFF = mwrap_libsystemd_capture::value_SD_MESSAGE_BATTERY_LOW_POWEROFF;
inline constexpr auto SD_MESSAGE_BATTERY_LOW_POWEROFF_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_BATTERY_LOW_POWEROFF_STR;
inline constexpr auto SD_MESSAGE_BATTERY_LOW_WARNING = mwrap_libsystemd_capture::value_SD_MESSAGE_BATTERY_LOW_WARNING;
inline constexpr auto SD_MESSAGE_BATTERY_LOW_WARNING_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_BATTERY_LOW_WARNING_STR;
inline constexpr auto SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE = mwrap_libsystemd_capture::value_SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE;
inline constexpr auto SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CANT_BREAK_ORDERING_CYCLE_STR;
inline constexpr auto SD_MESSAGE_COREDUMP = mwrap_libsystemd_capture::value_SD_MESSAGE_COREDUMP;
inline constexpr auto SD_MESSAGE_COREDUMP_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_COREDUMP_STR;
inline constexpr auto SD_MESSAGE_CORE_CAPABILITY_BOUNDING = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_CAPABILITY_BOUNDING;
inline constexpr auto SD_MESSAGE_CORE_CAPABILITY_BOUNDING_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_CAPABILITY_BOUNDING_STR;
inline constexpr auto SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER;
inline constexpr auto SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_CAPABILITY_BOUNDING_USER_STR;
inline constexpr auto SD_MESSAGE_CORE_DISABLE_PRIVILEGES = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_DISABLE_PRIVILEGES;
inline constexpr auto SD_MESSAGE_CORE_DISABLE_PRIVILEGES_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_DISABLE_PRIVILEGES_STR;
inline constexpr auto SD_MESSAGE_CORE_FD_SET_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_FD_SET_FAILED;
inline constexpr auto SD_MESSAGE_CORE_FD_SET_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_FD_SET_FAILED_STR;
inline constexpr auto SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED;
inline constexpr auto SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_ISOLATE_TARGET_FAILED_STR;
inline constexpr auto SD_MESSAGE_CORE_MAINLOOP_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_MAINLOOP_FAILED;
inline constexpr auto SD_MESSAGE_CORE_MAINLOOP_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_MAINLOOP_FAILED_STR;
inline constexpr auto SD_MESSAGE_CORE_MANAGER_ALLOCATE = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_MANAGER_ALLOCATE;
inline constexpr auto SD_MESSAGE_CORE_MANAGER_ALLOCATE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_MANAGER_ALLOCATE_STR;
inline constexpr auto SD_MESSAGE_CORE_NO_XDGDIR_PATH = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_NO_XDGDIR_PATH;
inline constexpr auto SD_MESSAGE_CORE_NO_XDGDIR_PATH_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_NO_XDGDIR_PATH_STR;
inline constexpr auto SD_MESSAGE_CORE_PID1_ENVIRONMENT = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_PID1_ENVIRONMENT;
inline constexpr auto SD_MESSAGE_CORE_PID1_ENVIRONMENT_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_PID1_ENVIRONMENT_STR;
inline constexpr auto SD_MESSAGE_CORE_START_TARGET_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_START_TARGET_FAILED;
inline constexpr auto SD_MESSAGE_CORE_START_TARGET_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CORE_START_TARGET_FAILED_STR;
inline constexpr auto SD_MESSAGE_CRASH_COREDUMP_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_COREDUMP_FAILED;
inline constexpr auto SD_MESSAGE_CRASH_COREDUMP_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_COREDUMP_FAILED_STR;
inline constexpr auto SD_MESSAGE_CRASH_COREDUMP_PID = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_COREDUMP_PID;
inline constexpr auto SD_MESSAGE_CRASH_COREDUMP_PID_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_COREDUMP_PID_STR;
inline constexpr auto SD_MESSAGE_CRASH_EXECLE_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_EXECLE_FAILED;
inline constexpr auto SD_MESSAGE_CRASH_EXECLE_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_EXECLE_FAILED_STR;
inline constexpr auto SD_MESSAGE_CRASH_EXIT = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_EXIT;
inline constexpr auto SD_MESSAGE_CRASH_EXIT_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_EXIT_STR;
inline constexpr auto SD_MESSAGE_CRASH_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_FAILED;
inline constexpr auto SD_MESSAGE_CRASH_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_FAILED_STR;
inline constexpr auto SD_MESSAGE_CRASH_FREEZE = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_FREEZE;
inline constexpr auto SD_MESSAGE_CRASH_FREEZE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_FREEZE_STR;
inline constexpr auto SD_MESSAGE_CRASH_NO_COREDUMP = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_NO_COREDUMP;
inline constexpr auto SD_MESSAGE_CRASH_NO_COREDUMP_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_NO_COREDUMP_STR;
inline constexpr auto SD_MESSAGE_CRASH_NO_FORK = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_NO_FORK;
inline constexpr auto SD_MESSAGE_CRASH_NO_FORK_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_NO_FORK_STR;
inline constexpr auto SD_MESSAGE_CRASH_PROCESS_SIGNAL = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_PROCESS_SIGNAL;
inline constexpr auto SD_MESSAGE_CRASH_PROCESS_SIGNAL_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_PROCESS_SIGNAL_STR;
inline constexpr auto SD_MESSAGE_CRASH_SHELL_FORK_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_SHELL_FORK_FAILED;
inline constexpr auto SD_MESSAGE_CRASH_SHELL_FORK_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_SHELL_FORK_FAILED_STR;
inline constexpr auto SD_MESSAGE_CRASH_SYSTEMD_SIGNAL = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_SYSTEMD_SIGNAL;
inline constexpr auto SD_MESSAGE_CRASH_SYSTEMD_SIGNAL_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_SYSTEMD_SIGNAL_STR;
inline constexpr auto SD_MESSAGE_CRASH_UNKNOWN_SIGNAL = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_UNKNOWN_SIGNAL;
inline constexpr auto SD_MESSAGE_CRASH_UNKNOWN_SIGNAL_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_UNKNOWN_SIGNAL_STR;
inline constexpr auto SD_MESSAGE_CRASH_WAITPID_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_WAITPID_FAILED;
inline constexpr auto SD_MESSAGE_CRASH_WAITPID_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_CRASH_WAITPID_FAILED_STR;
inline constexpr auto SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE = mwrap_libsystemd_capture::value_SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE;
inline constexpr auto SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_DELETING_JOB_BECAUSE_ORDERING_CYCLE_STR;
inline constexpr auto SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE = mwrap_libsystemd_capture::value_SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE;
inline constexpr auto SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_DEVICE_PATH_NOT_SUITABLE_STR;
inline constexpr auto SD_MESSAGE_DNSSEC_DOWNGRADE = mwrap_libsystemd_capture::value_SD_MESSAGE_DNSSEC_DOWNGRADE;
inline constexpr auto SD_MESSAGE_DNSSEC_DOWNGRADE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_DNSSEC_DOWNGRADE_STR;
inline constexpr auto SD_MESSAGE_DNSSEC_FAILURE = mwrap_libsystemd_capture::value_SD_MESSAGE_DNSSEC_FAILURE;
inline constexpr auto SD_MESSAGE_DNSSEC_FAILURE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_DNSSEC_FAILURE_STR;
inline constexpr auto SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED = mwrap_libsystemd_capture::value_SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED;
inline constexpr auto SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_DNSSEC_TRUST_ANCHOR_REVOKED_STR;
inline constexpr auto SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION = mwrap_libsystemd_capture::value_SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION;
inline constexpr auto SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_EK_ENROLLMENT_NEEDS_AUTHORIZATION_STR;
inline constexpr auto SD_MESSAGE_FACTORY_RESET = mwrap_libsystemd_capture::value_SD_MESSAGE_FACTORY_RESET;
inline constexpr auto SD_MESSAGE_FACTORY_RESET_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_FACTORY_RESET_STR;
inline constexpr auto SD_MESSAGE_FORWARD_SYSLOG_MISSED = mwrap_libsystemd_capture::value_SD_MESSAGE_FORWARD_SYSLOG_MISSED;
inline constexpr auto SD_MESSAGE_FORWARD_SYSLOG_MISSED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_FORWARD_SYSLOG_MISSED_STR;
inline constexpr auto SD_MESSAGE_HIBERNATE_KEY = mwrap_libsystemd_capture::value_SD_MESSAGE_HIBERNATE_KEY;
inline constexpr auto SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS = mwrap_libsystemd_capture::value_SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS;
inline constexpr auto SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_HIBERNATE_KEY_LONG_PRESS_STR;
inline constexpr auto SD_MESSAGE_HIBERNATE_KEY_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_HIBERNATE_KEY_STR;
inline constexpr auto SD_MESSAGE_INVALID_CONFIGURATION = mwrap_libsystemd_capture::value_SD_MESSAGE_INVALID_CONFIGURATION;
inline constexpr auto SD_MESSAGE_INVALID_CONFIGURATION_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_INVALID_CONFIGURATION_STR;
inline constexpr auto SD_MESSAGE_JOURNAL_DROPPED = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_DROPPED;
inline constexpr auto SD_MESSAGE_JOURNAL_DROPPED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_DROPPED_STR;
inline constexpr auto SD_MESSAGE_JOURNAL_MISSED = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_MISSED;
inline constexpr auto SD_MESSAGE_JOURNAL_MISSED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_MISSED_STR;
inline constexpr auto SD_MESSAGE_JOURNAL_START = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_START;
inline constexpr auto SD_MESSAGE_JOURNAL_START_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_START_STR;
inline constexpr auto SD_MESSAGE_JOURNAL_STOP = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_STOP;
inline constexpr auto SD_MESSAGE_JOURNAL_STOP_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_STOP_STR;
inline constexpr auto SD_MESSAGE_JOURNAL_USAGE = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_USAGE;
inline constexpr auto SD_MESSAGE_JOURNAL_USAGE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_JOURNAL_USAGE_STR;
inline constexpr auto SD_MESSAGE_LID_CLOSED = mwrap_libsystemd_capture::value_SD_MESSAGE_LID_CLOSED;
inline constexpr auto SD_MESSAGE_LID_CLOSED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_LID_CLOSED_STR;
inline constexpr auto SD_MESSAGE_LID_OPENED = mwrap_libsystemd_capture::value_SD_MESSAGE_LID_OPENED;
inline constexpr auto SD_MESSAGE_LID_OPENED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_LID_OPENED_STR;
inline constexpr auto SD_MESSAGE_MACHINE_START = mwrap_libsystemd_capture::value_SD_MESSAGE_MACHINE_START;
inline constexpr auto SD_MESSAGE_MACHINE_START_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_MACHINE_START_STR;
inline constexpr auto SD_MESSAGE_MACHINE_STOP = mwrap_libsystemd_capture::value_SD_MESSAGE_MACHINE_STOP;
inline constexpr auto SD_MESSAGE_MACHINE_STOP_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_MACHINE_STOP_STR;
inline constexpr auto SD_MESSAGE_MEMORY_TRIM = mwrap_libsystemd_capture::value_SD_MESSAGE_MEMORY_TRIM;
inline constexpr auto SD_MESSAGE_MEMORY_TRIM_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_MEMORY_TRIM_STR;
inline constexpr auto SD_MESSAGE_MISSING_DEPENDENCY = mwrap_libsystemd_capture::value_SD_MESSAGE_MISSING_DEPENDENCY;
inline constexpr auto SD_MESSAGE_MISSING_DEPENDENCY_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_MISSING_DEPENDENCY_STR;
inline constexpr auto SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE = mwrap_libsystemd_capture::value_SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE;
inline constexpr auto SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_MOUNT_POINT_PATH_NOT_SUITABLE_STR;
inline constexpr auto SD_MESSAGE_NOBODY_USER_UNSUITABLE = mwrap_libsystemd_capture::value_SD_MESSAGE_NOBODY_USER_UNSUITABLE;
inline constexpr auto SD_MESSAGE_NOBODY_USER_UNSUITABLE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_NOBODY_USER_UNSUITABLE_STR;
inline constexpr auto SD_MESSAGE_NON_CANONICAL_MOUNT = mwrap_libsystemd_capture::value_SD_MESSAGE_NON_CANONICAL_MOUNT;
inline constexpr auto SD_MESSAGE_NON_CANONICAL_MOUNT_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_NON_CANONICAL_MOUNT_STR;
inline constexpr auto SD_MESSAGE_OVERMOUNTING = mwrap_libsystemd_capture::value_SD_MESSAGE_OVERMOUNTING;
inline constexpr auto SD_MESSAGE_OVERMOUNTING_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_OVERMOUNTING_STR;
inline constexpr auto SD_MESSAGE_PORTABLE_ATTACHED = mwrap_libsystemd_capture::value_SD_MESSAGE_PORTABLE_ATTACHED;
inline constexpr auto SD_MESSAGE_PORTABLE_ATTACHED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_PORTABLE_ATTACHED_STR;
inline constexpr auto SD_MESSAGE_PORTABLE_DETACHED = mwrap_libsystemd_capture::value_SD_MESSAGE_PORTABLE_DETACHED;
inline constexpr auto SD_MESSAGE_PORTABLE_DETACHED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_PORTABLE_DETACHED_STR;
inline constexpr auto SD_MESSAGE_POWER_KEY = mwrap_libsystemd_capture::value_SD_MESSAGE_POWER_KEY;
inline constexpr auto SD_MESSAGE_POWER_KEY_LONG_PRESS = mwrap_libsystemd_capture::value_SD_MESSAGE_POWER_KEY_LONG_PRESS;
inline constexpr auto SD_MESSAGE_POWER_KEY_LONG_PRESS_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_POWER_KEY_LONG_PRESS_STR;
inline constexpr auto SD_MESSAGE_POWER_KEY_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_POWER_KEY_STR;
inline constexpr auto SD_MESSAGE_REBOOT_KEY = mwrap_libsystemd_capture::value_SD_MESSAGE_REBOOT_KEY;
inline constexpr auto SD_MESSAGE_REBOOT_KEY_LONG_PRESS = mwrap_libsystemd_capture::value_SD_MESSAGE_REBOOT_KEY_LONG_PRESS;
inline constexpr auto SD_MESSAGE_REBOOT_KEY_LONG_PRESS_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_REBOOT_KEY_LONG_PRESS_STR;
inline constexpr auto SD_MESSAGE_REBOOT_KEY_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_REBOOT_KEY_STR;
inline constexpr auto SD_MESSAGE_SEAT_START = mwrap_libsystemd_capture::value_SD_MESSAGE_SEAT_START;
inline constexpr auto SD_MESSAGE_SEAT_START_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SEAT_START_STR;
inline constexpr auto SD_MESSAGE_SEAT_STOP = mwrap_libsystemd_capture::value_SD_MESSAGE_SEAT_STOP;
inline constexpr auto SD_MESSAGE_SEAT_STOP_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SEAT_STOP_STR;
inline constexpr auto SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS = mwrap_libsystemd_capture::value_SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS;
inline constexpr auto SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SECURE_ATTENTION_KEY_PRESS_STR;
inline constexpr auto SD_MESSAGE_SELINUX_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_SELINUX_FAILED;
inline constexpr auto SD_MESSAGE_SELINUX_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SELINUX_FAILED_STR;
inline constexpr auto SD_MESSAGE_SESSION_START = mwrap_libsystemd_capture::value_SD_MESSAGE_SESSION_START;
inline constexpr auto SD_MESSAGE_SESSION_START_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SESSION_START_STR;
inline constexpr auto SD_MESSAGE_SESSION_STOP = mwrap_libsystemd_capture::value_SD_MESSAGE_SESSION_STOP;
inline constexpr auto SD_MESSAGE_SESSION_STOP_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SESSION_STOP_STR;
inline constexpr auto SD_MESSAGE_SHUTDOWN = mwrap_libsystemd_capture::value_SD_MESSAGE_SHUTDOWN;
inline constexpr auto SD_MESSAGE_SHUTDOWN_CANCELED = mwrap_libsystemd_capture::value_SD_MESSAGE_SHUTDOWN_CANCELED;
inline constexpr auto SD_MESSAGE_SHUTDOWN_CANCELED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SHUTDOWN_CANCELED_STR;
inline constexpr auto SD_MESSAGE_SHUTDOWN_ERROR = mwrap_libsystemd_capture::value_SD_MESSAGE_SHUTDOWN_ERROR;
inline constexpr auto SD_MESSAGE_SHUTDOWN_ERROR_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SHUTDOWN_ERROR_STR;
inline constexpr auto SD_MESSAGE_SHUTDOWN_SCHEDULED = mwrap_libsystemd_capture::value_SD_MESSAGE_SHUTDOWN_SCHEDULED;
inline constexpr auto SD_MESSAGE_SHUTDOWN_SCHEDULED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SHUTDOWN_SCHEDULED_STR;
inline constexpr auto SD_MESSAGE_SHUTDOWN_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SHUTDOWN_STR;
inline constexpr auto SD_MESSAGE_SLEEP_START = mwrap_libsystemd_capture::value_SD_MESSAGE_SLEEP_START;
inline constexpr auto SD_MESSAGE_SLEEP_START_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SLEEP_START_STR;
inline constexpr auto SD_MESSAGE_SLEEP_STOP = mwrap_libsystemd_capture::value_SD_MESSAGE_SLEEP_STOP;
inline constexpr auto SD_MESSAGE_SLEEP_STOP_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SLEEP_STOP_STR;
inline constexpr auto SD_MESSAGE_SMACK_FAILED_WRITE = mwrap_libsystemd_capture::value_SD_MESSAGE_SMACK_FAILED_WRITE;
inline constexpr auto SD_MESSAGE_SMACK_FAILED_WRITE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SMACK_FAILED_WRITE_STR;
inline constexpr auto SD_MESSAGE_SPAWN_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_SPAWN_FAILED;
inline constexpr auto SD_MESSAGE_SPAWN_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SPAWN_FAILED_STR;
inline constexpr auto SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION = mwrap_libsystemd_capture::value_SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION;
inline constexpr auto SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SRK_ENROLLMENT_NEEDS_AUTHORIZATION_STR;
inline constexpr auto SD_MESSAGE_STARTUP_FINISHED = mwrap_libsystemd_capture::value_SD_MESSAGE_STARTUP_FINISHED;
inline constexpr auto SD_MESSAGE_STARTUP_FINISHED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_STARTUP_FINISHED_STR;
inline constexpr auto SD_MESSAGE_SUSPEND_KEY = mwrap_libsystemd_capture::value_SD_MESSAGE_SUSPEND_KEY;
inline constexpr auto SD_MESSAGE_SUSPEND_KEY_LONG_PRESS = mwrap_libsystemd_capture::value_SD_MESSAGE_SUSPEND_KEY_LONG_PRESS;
inline constexpr auto SD_MESSAGE_SUSPEND_KEY_LONG_PRESS_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SUSPEND_KEY_LONG_PRESS_STR;
inline constexpr auto SD_MESSAGE_SUSPEND_KEY_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SUSPEND_KEY_STR;
inline constexpr auto SD_MESSAGE_SYSCTL_CHANGED = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSCTL_CHANGED;
inline constexpr auto SD_MESSAGE_SYSCTL_CHANGED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSCTL_CHANGED_STR;
inline constexpr auto SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED;
inline constexpr auto SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSTEMD_UDEV_SETTLE_DEPRECATED_STR;
inline constexpr auto SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED;
inline constexpr auto SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSTEM_ACCOUNT_REQUIRED_STR;
inline constexpr auto SD_MESSAGE_SYSTEM_DOCKED = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSTEM_DOCKED;
inline constexpr auto SD_MESSAGE_SYSTEM_DOCKED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSTEM_DOCKED_STR;
inline constexpr auto SD_MESSAGE_SYSTEM_UNDOCKED = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSTEM_UNDOCKED;
inline constexpr auto SD_MESSAGE_SYSTEM_UNDOCKED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSTEM_UNDOCKED_STR;
inline constexpr auto SD_MESSAGE_SYSV_GENERATOR_DEPRECATED = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSV_GENERATOR_DEPRECATED;
inline constexpr auto SD_MESSAGE_SYSV_GENERATOR_DEPRECATED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_SYSV_GENERATOR_DEPRECATED_STR;
inline constexpr auto SD_MESSAGE_TAINTED = mwrap_libsystemd_capture::value_SD_MESSAGE_TAINTED;
inline constexpr auto SD_MESSAGE_TAINTED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TAINTED_STR;
inline constexpr auto SD_MESSAGE_TIMEZONE_CHANGE = mwrap_libsystemd_capture::value_SD_MESSAGE_TIMEZONE_CHANGE;
inline constexpr auto SD_MESSAGE_TIMEZONE_CHANGE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TIMEZONE_CHANGE_STR;
inline constexpr auto SD_MESSAGE_TIME_BUMP = mwrap_libsystemd_capture::value_SD_MESSAGE_TIME_BUMP;
inline constexpr auto SD_MESSAGE_TIME_BUMP_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TIME_BUMP_STR;
inline constexpr auto SD_MESSAGE_TIME_CHANGE = mwrap_libsystemd_capture::value_SD_MESSAGE_TIME_CHANGE;
inline constexpr auto SD_MESSAGE_TIME_CHANGE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TIME_CHANGE_STR;
inline constexpr auto SD_MESSAGE_TIME_SYNC = mwrap_libsystemd_capture::value_SD_MESSAGE_TIME_SYNC;
inline constexpr auto SD_MESSAGE_TIME_SYNC_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TIME_SYNC_STR;
inline constexpr auto SD_MESSAGE_TPM2_CLEAR_REQUESTED = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM2_CLEAR_REQUESTED;
inline constexpr auto SD_MESSAGE_TPM2_CLEAR_REQUESTED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM2_CLEAR_REQUESTED_STR;
inline constexpr auto SD_MESSAGE_TPM_NVINDEX_EXHAUSTED = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_NVINDEX_EXHAUSTED;
inline constexpr auto SD_MESSAGE_TPM_NVINDEX_EXHAUSTED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_NVINDEX_EXHAUSTED_STR;
inline constexpr auto SD_MESSAGE_TPM_NVPCR_EXTEND = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_NVPCR_EXTEND;
inline constexpr auto SD_MESSAGE_TPM_NVPCR_EXTEND_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_NVPCR_EXTEND_STR;
inline constexpr auto SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED;
inline constexpr auto SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_NVPCR_UNAUTHORIZED_STR;
inline constexpr auto SD_MESSAGE_TPM_NVPCR_UNSUPPORTED = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_NVPCR_UNSUPPORTED;
inline constexpr auto SD_MESSAGE_TPM_NVPCR_UNSUPPORTED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_NVPCR_UNSUPPORTED_STR;
inline constexpr auto SD_MESSAGE_TPM_PCR_EXTEND = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_PCR_EXTEND;
inline constexpr auto SD_MESSAGE_TPM_PCR_EXTEND_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TPM_PCR_EXTEND_STR;
inline constexpr auto SD_MESSAGE_TRUNCATED_CORE = mwrap_libsystemd_capture::value_SD_MESSAGE_TRUNCATED_CORE;
inline constexpr auto SD_MESSAGE_TRUNCATED_CORE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_TRUNCATED_CORE_STR;
inline constexpr auto SD_MESSAGE_UNIT_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_FAILED;
inline constexpr auto SD_MESSAGE_UNIT_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_FAILED_STR;
inline constexpr auto SD_MESSAGE_UNIT_FAILURE_RESULT = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_FAILURE_RESULT;
inline constexpr auto SD_MESSAGE_UNIT_FAILURE_RESULT_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_FAILURE_RESULT_STR;
inline constexpr auto SD_MESSAGE_UNIT_OOMD_KILL = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_OOMD_KILL;
inline constexpr auto SD_MESSAGE_UNIT_OOMD_KILL_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_OOMD_KILL_STR;
inline constexpr auto SD_MESSAGE_UNIT_ORDERING_CYCLE = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_ORDERING_CYCLE;
inline constexpr auto SD_MESSAGE_UNIT_ORDERING_CYCLE_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_ORDERING_CYCLE_STR;
inline constexpr auto SD_MESSAGE_UNIT_OUT_OF_MEMORY = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_OUT_OF_MEMORY;
inline constexpr auto SD_MESSAGE_UNIT_OUT_OF_MEMORY_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_OUT_OF_MEMORY_STR;
inline constexpr auto SD_MESSAGE_UNIT_PROCESS_EXIT = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_PROCESS_EXIT;
inline constexpr auto SD_MESSAGE_UNIT_PROCESS_EXIT_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_PROCESS_EXIT_STR;
inline constexpr auto SD_MESSAGE_UNIT_RELOADED = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_RELOADED;
inline constexpr auto SD_MESSAGE_UNIT_RELOADED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_RELOADED_STR;
inline constexpr auto SD_MESSAGE_UNIT_RELOADING = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_RELOADING;
inline constexpr auto SD_MESSAGE_UNIT_RELOADING_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_RELOADING_STR;
inline constexpr auto SD_MESSAGE_UNIT_RESOURCES = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_RESOURCES;
inline constexpr auto SD_MESSAGE_UNIT_RESOURCES_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_RESOURCES_STR;
inline constexpr auto SD_MESSAGE_UNIT_RESTART_SCHEDULED = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_RESTART_SCHEDULED;
inline constexpr auto SD_MESSAGE_UNIT_RESTART_SCHEDULED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_RESTART_SCHEDULED_STR;
inline constexpr auto SD_MESSAGE_UNIT_SKIPPED = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_SKIPPED;
inline constexpr auto SD_MESSAGE_UNIT_SKIPPED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_SKIPPED_STR;
inline constexpr auto SD_MESSAGE_UNIT_STARTED = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_STARTED;
inline constexpr auto SD_MESSAGE_UNIT_STARTED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_STARTED_STR;
inline constexpr auto SD_MESSAGE_UNIT_STARTING = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_STARTING;
inline constexpr auto SD_MESSAGE_UNIT_STARTING_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_STARTING_STR;
inline constexpr auto SD_MESSAGE_UNIT_STOPPED = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_STOPPED;
inline constexpr auto SD_MESSAGE_UNIT_STOPPED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_STOPPED_STR;
inline constexpr auto SD_MESSAGE_UNIT_STOPPING = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_STOPPING;
inline constexpr auto SD_MESSAGE_UNIT_STOPPING_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_STOPPING_STR;
inline constexpr auto SD_MESSAGE_UNIT_SUCCESS = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_SUCCESS;
inline constexpr auto SD_MESSAGE_UNIT_SUCCESS_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNIT_SUCCESS_STR;
inline constexpr auto SD_MESSAGE_UNSAFE_USER_NAME = mwrap_libsystemd_capture::value_SD_MESSAGE_UNSAFE_USER_NAME;
inline constexpr auto SD_MESSAGE_UNSAFE_USER_NAME_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_UNSAFE_USER_NAME_STR;
inline constexpr auto SD_MESSAGE_USER_STARTUP_FINISHED = mwrap_libsystemd_capture::value_SD_MESSAGE_USER_STARTUP_FINISHED;
inline constexpr auto SD_MESSAGE_USER_STARTUP_FINISHED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_USER_STARTUP_FINISHED_STR;
inline constexpr auto SD_MESSAGE_VALGRIND_HELPER_FORK = mwrap_libsystemd_capture::value_SD_MESSAGE_VALGRIND_HELPER_FORK;
inline constexpr auto SD_MESSAGE_VALGRIND_HELPER_FORK_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_VALGRIND_HELPER_FORK_STR;
inline constexpr auto SD_MESSAGE_WATCHDOG_OPENED = mwrap_libsystemd_capture::value_SD_MESSAGE_WATCHDOG_OPENED;
inline constexpr auto SD_MESSAGE_WATCHDOG_OPENED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_WATCHDOG_OPENED_STR;
inline constexpr auto SD_MESSAGE_WATCHDOG_OPEN_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_WATCHDOG_OPEN_FAILED;
inline constexpr auto SD_MESSAGE_WATCHDOG_OPEN_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_WATCHDOG_OPEN_FAILED_STR;
inline constexpr auto SD_MESSAGE_WATCHDOG_PING_FAILED = mwrap_libsystemd_capture::value_SD_MESSAGE_WATCHDOG_PING_FAILED;
inline constexpr auto SD_MESSAGE_WATCHDOG_PING_FAILED_STR = mwrap_libsystemd_capture::value_SD_MESSAGE_WATCHDOG_PING_FAILED_STR;
inline constexpr auto SD_NOTICE = mwrap_libsystemd_capture::value_SD_NOTICE;
inline constexpr auto SD_VARLINK_ERROR_DISCONNECTED = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_DISCONNECTED;
inline constexpr auto SD_VARLINK_ERROR_EXPECTED_MORE = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_EXPECTED_MORE;
inline constexpr auto SD_VARLINK_ERROR_EXPECTED_UPGRADE = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_EXPECTED_UPGRADE;
inline constexpr auto SD_VARLINK_ERROR_INTERACTIVE_AUTHENTICATION_REQUIRED = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_INTERACTIVE_AUTHENTICATION_REQUIRED;
inline constexpr auto SD_VARLINK_ERROR_INTERFACE_NOT_FOUND = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_INTERFACE_NOT_FOUND;
inline constexpr auto SD_VARLINK_ERROR_INVALID_PARAMETER = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_INVALID_PARAMETER;
inline constexpr auto SD_VARLINK_ERROR_METHOD_NOT_FOUND = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_METHOD_NOT_FOUND;
inline constexpr auto SD_VARLINK_ERROR_METHOD_NOT_IMPLEMENTED = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_METHOD_NOT_IMPLEMENTED;
inline constexpr auto SD_VARLINK_ERROR_PERMISSION_DENIED = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_PERMISSION_DENIED;
inline constexpr auto SD_VARLINK_ERROR_PROTOCOL = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_PROTOCOL;
inline constexpr auto SD_VARLINK_ERROR_SYSTEM = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_SYSTEM;
inline constexpr auto SD_VARLINK_ERROR_TIMEOUT = mwrap_libsystemd_capture::value_SD_VARLINK_ERROR_TIMEOUT;
inline constexpr auto SD_VARLINK_SERVER_MODE_MKDIR_0755 = mwrap_libsystemd_capture::value_SD_VARLINK_SERVER_MODE_MKDIR_0755;
inline constexpr auto SD_WARNING = mwrap_libsystemd_capture::value_SD_WARNING;
inline constexpr auto sd_json_dispatch_int = mwrap_libsystemd_capture::value_sd_json_dispatch_int;
inline constexpr auto sd_json_dispatch_uint = mwrap_libsystemd_capture::value_sd_json_dispatch_uint;

// Whether `a` is one of the IDs that follow.
template <class... Ids>
int sd_id128_in_set(::sd_id128_t a, Ids... ids) {
    return ((a.qwords[0] == ids.qwords[0] && a.qwords[1] == ids.qwords[1]) || ...);
}
// Whether the error `e` has one of the names that follow.
template <class... Names>
int sd_bus_error_has_names(const ::sd_bus_error* e, Names... names) {
    const char* const all[] = {names..., nullptr};
    return ::sd_bus_error_has_names_sentinel(e, names..., static_cast<const char*>(nullptr)) && all[0] != nullptr;
}
}  // namespace mcpplibs::mwrap::libsystemd::macros

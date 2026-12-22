// mcpplibs.mwrap.libgit2.macros — the macros of the headers that are values, types or computations, under
// their original names in mcpplibs::mwrap::libgit2::macros (a named module cannot export a macro).
// An initializer (`GIT_CLONE_OPTIONS_INIT`) is a constant of the type it initializes.
module;
#if defined(_MSC_VER)    // <git2/sys/stream.h> names ssize_t, which the Windows SDK declares as SSIZE_T only
#include <BaseTsd.h>
typedef SSIZE_T ssize_t;
#endif
#include <git2/annotated_commit.h>
#include <git2/apply.h>
#include <git2/attr.h>
#include <git2/blame.h>
#include <git2/blob.h>
#include <git2/branch.h>
#include <git2/buffer.h>
#include <git2/cert.h>
#include <git2/checkout.h>
#include <git2/cherrypick.h>
#include <git2/clone.h>
#include <git2/commit.h>
#include <git2/common.h>
#include <git2/config.h>
#include <git2/credential.h>
#include <git2/credential_helpers.h>
#include <git2/deprecated.h>
#include <git2/describe.h>
#include <git2/diff.h>
#include <git2/email.h>
#include <git2/errors.h>
#include <git2/filter.h>
#include <git2/global.h>
#include <git2/graph.h>
#include <git2/ignore.h>
#include <git2/indexer.h>
#include <git2/index.h>
#include <git2/mailmap.h>
#include <git2/merge.h>
#include <git2/message.h>
#include <git2/net.h>
#include <git2/notes.h>
#include <git2/object.h>
#include <git2/odb_backend.h>
#include <git2/odb.h>
#include <git2/oidarray.h>
#include <git2/oid.h>
#include <git2/pack.h>
#include <git2/patch.h>
#include <git2/pathspec.h>
#include <git2/proxy.h>
#include <git2/rebase.h>
#include <git2/refdb.h>
#include <git2/reflog.h>
#include <git2/refs.h>
#include <git2/refspec.h>
#include <git2/remote.h>
#include <git2/repository.h>
#include <git2/reset.h>
#include <git2/revert.h>
#include <git2/revparse.h>
#include <git2/revwalk.h>
#include <git2/signature.h>
#include <git2/stash.h>
#include <git2/status.h>
#include <git2/strarray.h>
#include <git2/submodule.h>
#include <git2/sys/alloc.h>
#include <git2/sys/commit_graph.h>
#include <git2/sys/commit.h>
#include <git2/sys/config.h>
#include <git2/sys/credential.h>
#include <git2/sys/diff.h>
#include <git2/sys/email.h>
#include <git2/sys/errors.h>
#include <git2/sys/filter.h>
#include <git2/sys/hashsig.h>
#include <git2/sys/index.h>
#include <git2/sys/mempack.h>
#include <git2/sys/merge.h>
#include <git2/sys/midx.h>
#include <git2/sys/odb_backend.h>
#include <git2/sys/openssl.h>
#include <git2/sys/path.h>
#include <git2/sys/refdb_backend.h>
#include <git2/sys/refs.h>
#include <git2/sys/remote.h>
#include <git2/sys/repository.h>
#include <git2/sys/stream.h>
#include <git2/sys/transport.h>
#include <git2/tag.h>
#include <git2/trace.h>
#include <git2/transaction.h>
#include <git2/transport.h>
#include <git2/tree.h>
#include <git2/types.h>
#include <git2/version.h>
#include <git2/worktree.h>

namespace mwrap_libgit2_capture {
inline constexpr auto value_GITERR_CALLBACK = (GITERR_CALLBACK);
inline constexpr auto value_GITERR_CHECKOUT = (GITERR_CHECKOUT);
inline constexpr auto value_GITERR_CHERRYPICK = (GITERR_CHERRYPICK);
inline constexpr auto value_GITERR_CONFIG = (GITERR_CONFIG);
inline constexpr auto value_GITERR_DESCRIBE = (GITERR_DESCRIBE);
inline constexpr auto value_GITERR_FETCHHEAD = (GITERR_FETCHHEAD);
inline constexpr auto value_GITERR_FILESYSTEM = (GITERR_FILESYSTEM);
inline constexpr auto value_GITERR_FILTER = (GITERR_FILTER);
inline constexpr auto value_GITERR_INDEX = (GITERR_INDEX);
inline constexpr auto value_GITERR_INDEXER = (GITERR_INDEXER);
inline constexpr auto value_GITERR_INVALID = (GITERR_INVALID);
inline constexpr auto value_GITERR_MERGE = (GITERR_MERGE);
inline constexpr auto value_GITERR_NET = (GITERR_NET);
inline constexpr auto value_GITERR_NOMEMORY = (GITERR_NOMEMORY);
inline constexpr auto value_GITERR_NONE = (GITERR_NONE);
inline constexpr auto value_GITERR_OBJECT = (GITERR_OBJECT);
inline constexpr auto value_GITERR_ODB = (GITERR_ODB);
inline constexpr auto value_GITERR_OS = (GITERR_OS);
inline constexpr auto value_GITERR_PATCH = (GITERR_PATCH);
inline constexpr auto value_GITERR_REBASE = (GITERR_REBASE);
inline constexpr auto value_GITERR_REFERENCE = (GITERR_REFERENCE);
inline constexpr auto value_GITERR_REGEX = (GITERR_REGEX);
inline constexpr auto value_GITERR_REPOSITORY = (GITERR_REPOSITORY);
inline constexpr auto value_GITERR_REVERT = (GITERR_REVERT);
inline constexpr auto value_GITERR_SHA1 = (GITERR_SHA1);
inline constexpr auto value_GITERR_SSH = (GITERR_SSH);
inline constexpr auto value_GITERR_SSL = (GITERR_SSL);
inline constexpr auto value_GITERR_STASH = (GITERR_STASH);
inline constexpr auto value_GITERR_SUBMODULE = (GITERR_SUBMODULE);
inline constexpr auto value_GITERR_TAG = (GITERR_TAG);
inline constexpr auto value_GITERR_THREAD = (GITERR_THREAD);
inline constexpr auto value_GITERR_TREE = (GITERR_TREE);
inline constexpr auto value_GITERR_WORKTREE = (GITERR_WORKTREE);
inline constexpr auto value_GITERR_ZLIB = (GITERR_ZLIB);
inline constexpr git_apply_options value_GIT_APPLY_OPTIONS_INIT = GIT_APPLY_OPTIONS_INIT;
inline constexpr auto value_GIT_APPLY_OPTIONS_VERSION = (GIT_APPLY_OPTIONS_VERSION);
inline constexpr auto value_GIT_ATTR_CHECK_FILE_THEN_INDEX = (GIT_ATTR_CHECK_FILE_THEN_INDEX);
inline constexpr auto value_GIT_ATTR_CHECK_INCLUDE_COMMIT = (GIT_ATTR_CHECK_INCLUDE_COMMIT);
inline constexpr auto value_GIT_ATTR_CHECK_INCLUDE_HEAD = (GIT_ATTR_CHECK_INCLUDE_HEAD);
inline constexpr auto value_GIT_ATTR_CHECK_INDEX_ONLY = (GIT_ATTR_CHECK_INDEX_ONLY);
inline constexpr auto value_GIT_ATTR_CHECK_INDEX_THEN_FILE = (GIT_ATTR_CHECK_INDEX_THEN_FILE);
inline constexpr auto value_GIT_ATTR_CHECK_NO_SYSTEM = (GIT_ATTR_CHECK_NO_SYSTEM);
inline constexpr auto value_GIT_ATTR_FALSE_T = (GIT_ATTR_FALSE_T);
inline constexpr git_attr_options value_GIT_ATTR_OPTIONS_INIT = GIT_ATTR_OPTIONS_INIT;
inline constexpr auto value_GIT_ATTR_OPTIONS_VERSION = (GIT_ATTR_OPTIONS_VERSION);
inline constexpr auto value_GIT_ATTR_TRUE_T = (GIT_ATTR_TRUE_T);
inline constexpr auto value_GIT_ATTR_UNSPECIFIED_T = (GIT_ATTR_UNSPECIFIED_T);
inline constexpr auto value_GIT_ATTR_VALUE_T = (GIT_ATTR_VALUE_T);
inline constexpr git_blame_options value_GIT_BLAME_OPTIONS_INIT = GIT_BLAME_OPTIONS_INIT;
inline constexpr auto value_GIT_BLAME_OPTIONS_VERSION = (GIT_BLAME_OPTIONS_VERSION);
inline constexpr auto value_GIT_BLOB_FILTER_ATTTRIBUTES_FROM_HEAD = (GIT_BLOB_FILTER_ATTTRIBUTES_FROM_HEAD);
inline constexpr git_blob_filter_options value_GIT_BLOB_FILTER_OPTIONS_INIT = GIT_BLOB_FILTER_OPTIONS_INIT;
inline constexpr auto value_GIT_BLOB_FILTER_OPTIONS_VERSION = (GIT_BLOB_FILTER_OPTIONS_VERSION);
inline constexpr git_buf value_GIT_BUF_INIT = GIT_BUF_INIT;
inline constexpr git_checkout_options value_GIT_CHECKOUT_OPTIONS_INIT = GIT_CHECKOUT_OPTIONS_INIT;
inline constexpr auto value_GIT_CHECKOUT_OPTIONS_VERSION = (GIT_CHECKOUT_OPTIONS_VERSION);
inline constexpr git_cherrypick_options value_GIT_CHERRYPICK_OPTIONS_INIT = GIT_CHERRYPICK_OPTIONS_INIT;
inline constexpr auto value_GIT_CHERRYPICK_OPTIONS_VERSION = (GIT_CHERRYPICK_OPTIONS_VERSION);
inline constexpr git_clone_options value_GIT_CLONE_OPTIONS_INIT = GIT_CLONE_OPTIONS_INIT;
inline constexpr auto value_GIT_CLONE_OPTIONS_VERSION = (GIT_CLONE_OPTIONS_VERSION);
inline constexpr git_commit_create_options value_GIT_COMMIT_CREATE_OPTIONS_INIT = GIT_COMMIT_CREATE_OPTIONS_INIT;
inline constexpr auto value_GIT_COMMIT_CREATE_OPTIONS_VERSION = (GIT_COMMIT_CREATE_OPTIONS_VERSION);
inline constexpr git_commit_graph_open_options value_GIT_COMMIT_GRAPH_OPEN_OPTIONS_INIT = GIT_COMMIT_GRAPH_OPEN_OPTIONS_INIT;
inline constexpr auto value_GIT_COMMIT_GRAPH_OPEN_OPTIONS_VERSION = (GIT_COMMIT_GRAPH_OPEN_OPTIONS_VERSION);
inline constexpr git_commit_graph_writer_options value_GIT_COMMIT_GRAPH_WRITER_OPTIONS_INIT = GIT_COMMIT_GRAPH_WRITER_OPTIONS_INIT;
inline constexpr auto value_GIT_COMMIT_GRAPH_WRITER_OPTIONS_VERSION = (GIT_COMMIT_GRAPH_WRITER_OPTIONS_VERSION);
inline constexpr git_config_backend value_GIT_CONFIG_BACKEND_INIT = GIT_CONFIG_BACKEND_INIT;
inline constexpr git_config_backend_memory_options value_GIT_CONFIG_BACKEND_MEMORY_OPTIONS_INIT = GIT_CONFIG_BACKEND_MEMORY_OPTIONS_INIT;
inline constexpr auto value_GIT_CONFIG_BACKEND_MEMORY_OPTIONS_VERSION = (GIT_CONFIG_BACKEND_MEMORY_OPTIONS_VERSION);
inline constexpr auto value_GIT_CONFIG_BACKEND_VERSION = (GIT_CONFIG_BACKEND_VERSION);
inline constexpr auto value_GIT_CREDTYPE_DEFAULT = (GIT_CREDTYPE_DEFAULT);
inline constexpr auto value_GIT_CREDTYPE_SSH_CUSTOM = (GIT_CREDTYPE_SSH_CUSTOM);
inline constexpr auto value_GIT_CREDTYPE_SSH_INTERACTIVE = (GIT_CREDTYPE_SSH_INTERACTIVE);
inline constexpr auto value_GIT_CREDTYPE_SSH_KEY = (GIT_CREDTYPE_SSH_KEY);
inline constexpr auto value_GIT_CREDTYPE_SSH_MEMORY = (GIT_CREDTYPE_SSH_MEMORY);
inline constexpr auto value_GIT_CREDTYPE_USERNAME = (GIT_CREDTYPE_USERNAME);
inline constexpr auto value_GIT_CREDTYPE_USERPASS_PLAINTEXT = (GIT_CREDTYPE_USERPASS_PLAINTEXT);
inline constexpr auto value_GIT_CVAR_FALSE = (GIT_CVAR_FALSE);
inline constexpr auto value_GIT_CVAR_INT32 = (GIT_CVAR_INT32);
inline constexpr auto value_GIT_CVAR_STRING = (GIT_CVAR_STRING);
inline constexpr auto value_GIT_CVAR_TRUE = (GIT_CVAR_TRUE);
inline constexpr const char* value_GIT_DEFAULT_PORT = GIT_DEFAULT_PORT;
inline constexpr auto value_GIT_DESCRIBE_DEFAULT_ABBREVIATED_SIZE = (GIT_DESCRIBE_DEFAULT_ABBREVIATED_SIZE);
inline constexpr auto value_GIT_DESCRIBE_DEFAULT_MAX_CANDIDATES_TAGS = (GIT_DESCRIBE_DEFAULT_MAX_CANDIDATES_TAGS);
inline constexpr git_describe_format_options value_GIT_DESCRIBE_FORMAT_OPTIONS_INIT = GIT_DESCRIBE_FORMAT_OPTIONS_INIT;
inline constexpr auto value_GIT_DESCRIBE_FORMAT_OPTIONS_VERSION = (GIT_DESCRIBE_FORMAT_OPTIONS_VERSION);
inline constexpr git_describe_options value_GIT_DESCRIBE_OPTIONS_INIT = GIT_DESCRIBE_OPTIONS_INIT;
inline constexpr auto value_GIT_DESCRIBE_OPTIONS_VERSION = (GIT_DESCRIBE_OPTIONS_VERSION);
inline constexpr git_diff_find_options value_GIT_DIFF_FIND_OPTIONS_INIT = GIT_DIFF_FIND_OPTIONS_INIT;
inline constexpr auto value_GIT_DIFF_FIND_OPTIONS_VERSION = (GIT_DIFF_FIND_OPTIONS_VERSION);
inline constexpr git_diff_format_email_options value_GIT_DIFF_FORMAT_EMAIL_OPTIONS_INIT = GIT_DIFF_FORMAT_EMAIL_OPTIONS_INIT;
inline constexpr auto value_GIT_DIFF_FORMAT_EMAIL_OPTIONS_VERSION = (GIT_DIFF_FORMAT_EMAIL_OPTIONS_VERSION);
inline constexpr auto value_GIT_DIFF_HUNK_HEADER_SIZE = (GIT_DIFF_HUNK_HEADER_SIZE);
inline constexpr git_diff_options value_GIT_DIFF_OPTIONS_INIT = GIT_DIFF_OPTIONS_INIT;
inline constexpr auto value_GIT_DIFF_OPTIONS_VERSION = (GIT_DIFF_OPTIONS_VERSION);
inline constexpr git_diff_parse_options value_GIT_DIFF_PARSE_OPTIONS_INIT = GIT_DIFF_PARSE_OPTIONS_INIT;
inline constexpr auto value_GIT_DIFF_PARSE_OPTIONS_VERSION = (GIT_DIFF_PARSE_OPTIONS_VERSION);
inline constexpr git_diff_patchid_options value_GIT_DIFF_PATCHID_OPTIONS_INIT = GIT_DIFF_PATCHID_OPTIONS_INIT;
inline constexpr auto value_GIT_DIFF_PATCHID_OPTIONS_VERSION = (GIT_DIFF_PATCHID_OPTIONS_VERSION);
inline constexpr git_diff_perfdata value_GIT_DIFF_PERFDATA_INIT = GIT_DIFF_PERFDATA_INIT;
inline constexpr auto value_GIT_DIFF_PERFDATA_VERSION = (GIT_DIFF_PERFDATA_VERSION);
inline constexpr git_email_create_options value_GIT_EMAIL_CREATE_OPTIONS_INIT = GIT_EMAIL_CREATE_OPTIONS_INIT;
inline constexpr auto value_GIT_EMAIL_CREATE_OPTIONS_VERSION = (GIT_EMAIL_CREATE_OPTIONS_VERSION);
inline constexpr auto value_GIT_ERROR_SHA1 = (GIT_ERROR_SHA1);
inline constexpr git_fetch_options value_GIT_FETCH_OPTIONS_INIT = GIT_FETCH_OPTIONS_INIT;
inline constexpr auto value_GIT_FETCH_OPTIONS_VERSION = (GIT_FETCH_OPTIONS_VERSION);
inline constexpr const char* value_GIT_FILTER_CRLF = GIT_FILTER_CRLF;
inline constexpr auto value_GIT_FILTER_CRLF_PRIORITY = (GIT_FILTER_CRLF_PRIORITY);
inline constexpr auto value_GIT_FILTER_DRIVER_PRIORITY = (GIT_FILTER_DRIVER_PRIORITY);
inline constexpr const char* value_GIT_FILTER_IDENT = GIT_FILTER_IDENT;
inline constexpr auto value_GIT_FILTER_IDENT_PRIORITY = (GIT_FILTER_IDENT_PRIORITY);
inline constexpr git_filter value_GIT_FILTER_INIT = GIT_FILTER_INIT;
inline constexpr git_filter_options value_GIT_FILTER_OPTIONS_INIT = GIT_FILTER_OPTIONS_INIT;
inline constexpr auto value_GIT_FILTER_OPTIONS_VERSION = (GIT_FILTER_OPTIONS_VERSION);
inline constexpr auto value_GIT_FILTER_VERSION = (GIT_FILTER_VERSION);
inline constexpr auto value_GIT_IDXENTRY_ADDED = (GIT_IDXENTRY_ADDED);
inline constexpr auto value_GIT_IDXENTRY_CONFLICTED = (GIT_IDXENTRY_CONFLICTED);
inline constexpr auto value_GIT_IDXENTRY_EXTENDED = (GIT_IDXENTRY_EXTENDED);
inline constexpr auto value_GIT_IDXENTRY_EXTENDED2 = (GIT_IDXENTRY_EXTENDED2);
inline constexpr auto value_GIT_IDXENTRY_EXTENDED_FLAGS = (GIT_IDXENTRY_EXTENDED_FLAGS);
inline constexpr auto value_GIT_IDXENTRY_HASHED = (GIT_IDXENTRY_HASHED);
inline constexpr auto value_GIT_IDXENTRY_INTENT_TO_ADD = (GIT_IDXENTRY_INTENT_TO_ADD);
inline constexpr auto value_GIT_IDXENTRY_NAMEMASK = (GIT_IDXENTRY_NAMEMASK);
inline constexpr auto value_GIT_IDXENTRY_NEW_SKIP_WORKTREE = (GIT_IDXENTRY_NEW_SKIP_WORKTREE);
inline constexpr auto value_GIT_IDXENTRY_REMOVE = (GIT_IDXENTRY_REMOVE);
inline constexpr auto value_GIT_IDXENTRY_SKIP_WORKTREE = (GIT_IDXENTRY_SKIP_WORKTREE);
inline constexpr auto value_GIT_IDXENTRY_STAGEMASK = (GIT_IDXENTRY_STAGEMASK);
inline constexpr auto value_GIT_IDXENTRY_STAGESHIFT = (GIT_IDXENTRY_STAGESHIFT);
inline constexpr auto value_GIT_IDXENTRY_UNHASHED = (GIT_IDXENTRY_UNHASHED);
inline constexpr auto value_GIT_IDXENTRY_UNPACKED = (GIT_IDXENTRY_UNPACKED);
inline constexpr auto value_GIT_IDXENTRY_UPDATE = (GIT_IDXENTRY_UPDATE);
inline constexpr auto value_GIT_IDXENTRY_UPTODATE = (GIT_IDXENTRY_UPTODATE);
inline constexpr auto value_GIT_IDXENTRY_VALID = (GIT_IDXENTRY_VALID);
inline constexpr auto value_GIT_IDXENTRY_WT_REMOVE = (GIT_IDXENTRY_WT_REMOVE);
inline constexpr auto value_GIT_INDEXCAP_FROM_OWNER = (GIT_INDEXCAP_FROM_OWNER);
inline constexpr auto value_GIT_INDEXCAP_IGNORE_CASE = (GIT_INDEXCAP_IGNORE_CASE);
inline constexpr auto value_GIT_INDEXCAP_NO_FILEMODE = (GIT_INDEXCAP_NO_FILEMODE);
inline constexpr auto value_GIT_INDEXCAP_NO_SYMLINKS = (GIT_INDEXCAP_NO_SYMLINKS);
inline constexpr git_indexer_options value_GIT_INDEXER_OPTIONS_INIT = GIT_INDEXER_OPTIONS_INIT;
inline constexpr auto value_GIT_INDEXER_OPTIONS_VERSION = (GIT_INDEXER_OPTIONS_VERSION);
inline constexpr auto value_GIT_INDEX_ENTRY_NAMEMASK = (GIT_INDEX_ENTRY_NAMEMASK);
inline constexpr auto value_GIT_INDEX_ENTRY_STAGEMASK = (GIT_INDEX_ENTRY_STAGEMASK);
inline constexpr auto value_GIT_INDEX_ENTRY_STAGESHIFT = (GIT_INDEX_ENTRY_STAGESHIFT);
inline constexpr auto value_GIT_MERGE_CONFLICT_MARKER_SIZE = (GIT_MERGE_CONFLICT_MARKER_SIZE);
inline constexpr const char* value_GIT_MERGE_DRIVER_BINARY = GIT_MERGE_DRIVER_BINARY;
inline constexpr const char* value_GIT_MERGE_DRIVER_TEXT = GIT_MERGE_DRIVER_TEXT;
inline constexpr const char* value_GIT_MERGE_DRIVER_UNION = GIT_MERGE_DRIVER_UNION;
inline constexpr auto value_GIT_MERGE_DRIVER_VERSION = (GIT_MERGE_DRIVER_VERSION);
inline constexpr git_merge_file_input value_GIT_MERGE_FILE_INPUT_INIT = GIT_MERGE_FILE_INPUT_INIT;
inline constexpr auto value_GIT_MERGE_FILE_INPUT_VERSION = (GIT_MERGE_FILE_INPUT_VERSION);
inline constexpr git_merge_file_options value_GIT_MERGE_FILE_OPTIONS_INIT = GIT_MERGE_FILE_OPTIONS_INIT;
inline constexpr auto value_GIT_MERGE_FILE_OPTIONS_VERSION = (GIT_MERGE_FILE_OPTIONS_VERSION);
inline constexpr git_merge_options value_GIT_MERGE_OPTIONS_INIT = GIT_MERGE_OPTIONS_INIT;
inline constexpr auto value_GIT_MERGE_OPTIONS_VERSION = (GIT_MERGE_OPTIONS_VERSION);
inline constexpr git_midx_writer_options value_GIT_MIDX_WRITER_OPTIONS_INIT = GIT_MIDX_WRITER_OPTIONS_INIT;
inline constexpr auto value_GIT_MIDX_WRITER_OPTIONS_VERSION = (GIT_MIDX_WRITER_OPTIONS_VERSION);
inline constexpr auto value_GIT_OBJECT_SIZE_MAX = (GIT_OBJECT_SIZE_MAX);
inline constexpr auto value_GIT_OBJ_ANY = (GIT_OBJ_ANY);
inline constexpr auto value_GIT_OBJ_BAD = (GIT_OBJ_BAD);
inline constexpr auto value_GIT_OBJ_BLOB = (GIT_OBJ_BLOB);
inline constexpr auto value_GIT_OBJ_COMMIT = (GIT_OBJ_COMMIT);
inline constexpr auto value_GIT_OBJ_OFS_DELTA = (GIT_OBJ_OFS_DELTA);
inline constexpr auto value_GIT_OBJ_REF_DELTA = (GIT_OBJ_REF_DELTA);
inline constexpr auto value_GIT_OBJ_TAG = (GIT_OBJ_TAG);
inline constexpr auto value_GIT_OBJ_TREE = (GIT_OBJ_TREE);
inline constexpr auto value_GIT_OBJ__EXT1 = (GIT_OBJ__EXT1);
inline constexpr auto value_GIT_OBJ__EXT2 = (GIT_OBJ__EXT2);
inline constexpr git_odb_backend value_GIT_ODB_BACKEND_INIT = GIT_ODB_BACKEND_INIT;
inline constexpr git_odb_backend_loose_options value_GIT_ODB_BACKEND_LOOSE_OPTIONS_INIT = GIT_ODB_BACKEND_LOOSE_OPTIONS_INIT;
inline constexpr auto value_GIT_ODB_BACKEND_LOOSE_OPTIONS_VERSION = (GIT_ODB_BACKEND_LOOSE_OPTIONS_VERSION);
inline constexpr git_odb_backend_pack_options value_GIT_ODB_BACKEND_PACK_OPTIONS_INIT = GIT_ODB_BACKEND_PACK_OPTIONS_INIT;
inline constexpr auto value_GIT_ODB_BACKEND_PACK_OPTIONS_VERSION = (GIT_ODB_BACKEND_PACK_OPTIONS_VERSION);
inline constexpr auto value_GIT_ODB_BACKEND_VERSION = (GIT_ODB_BACKEND_VERSION);
inline constexpr git_odb_options value_GIT_ODB_OPTIONS_INIT = GIT_ODB_OPTIONS_INIT;
inline constexpr auto value_GIT_ODB_OPTIONS_VERSION = (GIT_ODB_OPTIONS_VERSION);
inline constexpr auto value_GIT_OID_DEFAULT = (GIT_OID_DEFAULT);
inline constexpr auto value_GIT_OID_HEXSZ = (GIT_OID_HEXSZ);
inline constexpr const char* value_GIT_OID_HEX_ZERO = GIT_OID_HEX_ZERO;
inline constexpr auto value_GIT_OID_MAX_HEXSIZE = (GIT_OID_MAX_HEXSIZE);
inline constexpr auto value_GIT_OID_MAX_SIZE = (GIT_OID_MAX_SIZE);
inline constexpr auto value_GIT_OID_MINPREFIXLEN = (GIT_OID_MINPREFIXLEN);
inline constexpr auto value_GIT_OID_RAWSZ = (GIT_OID_RAWSZ);
inline constexpr auto value_GIT_OID_SHA1_HEXSIZE = (GIT_OID_SHA1_HEXSIZE);
inline constexpr const char* value_GIT_OID_SHA1_HEXZERO = GIT_OID_SHA1_HEXZERO;
inline constexpr auto value_GIT_OID_SHA1_SIZE = (GIT_OID_SHA1_SIZE);
inline constexpr git_oid value_GIT_OID_SHA1_ZERO = GIT_OID_SHA1_ZERO;
inline constexpr auto value_GIT_PATH_LIST_SEPARATOR = (GIT_PATH_LIST_SEPARATOR);
inline constexpr auto value_GIT_PATH_MAX = (GIT_PATH_MAX);
inline constexpr git_proxy_options value_GIT_PROXY_OPTIONS_INIT = GIT_PROXY_OPTIONS_INIT;
inline constexpr auto value_GIT_PROXY_OPTIONS_VERSION = (GIT_PROXY_OPTIONS_VERSION);
inline constexpr git_push_options value_GIT_PUSH_OPTIONS_INIT = GIT_PUSH_OPTIONS_INIT;
inline constexpr auto value_GIT_PUSH_OPTIONS_VERSION = (GIT_PUSH_OPTIONS_VERSION);
inline constexpr auto value_GIT_REBASE_NO_OPERATION = (GIT_REBASE_NO_OPERATION);
inline constexpr git_rebase_options value_GIT_REBASE_OPTIONS_INIT = GIT_REBASE_OPTIONS_INIT;
inline constexpr auto value_GIT_REBASE_OPTIONS_VERSION = (GIT_REBASE_OPTIONS_VERSION);
inline constexpr git_refdb_backend value_GIT_REFDB_BACKEND_INIT = GIT_REFDB_BACKEND_INIT;
inline constexpr auto value_GIT_REFDB_BACKEND_VERSION = (GIT_REFDB_BACKEND_VERSION);
inline constexpr auto value_GIT_REF_FORMAT_ALLOW_ONELEVEL = (GIT_REF_FORMAT_ALLOW_ONELEVEL);
inline constexpr auto value_GIT_REF_FORMAT_NORMAL = (GIT_REF_FORMAT_NORMAL);
inline constexpr auto value_GIT_REF_FORMAT_REFSPEC_PATTERN = (GIT_REF_FORMAT_REFSPEC_PATTERN);
inline constexpr auto value_GIT_REF_FORMAT_REFSPEC_SHORTHAND = (GIT_REF_FORMAT_REFSPEC_SHORTHAND);
inline constexpr auto value_GIT_REF_INVALID = (GIT_REF_INVALID);
inline constexpr auto value_GIT_REF_LISTALL = (GIT_REF_LISTALL);
inline constexpr auto value_GIT_REF_OID = (GIT_REF_OID);
inline constexpr auto value_GIT_REF_SYMBOLIC = (GIT_REF_SYMBOLIC);
inline constexpr git_remote_callbacks value_GIT_REMOTE_CALLBACKS_INIT = GIT_REMOTE_CALLBACKS_INIT;
inline constexpr auto value_GIT_REMOTE_CALLBACKS_VERSION = (GIT_REMOTE_CALLBACKS_VERSION);
inline constexpr git_remote_connect_options value_GIT_REMOTE_CONNECT_OPTIONS_INIT = GIT_REMOTE_CONNECT_OPTIONS_INIT;
inline constexpr auto value_GIT_REMOTE_CONNECT_OPTIONS_VERSION = (GIT_REMOTE_CONNECT_OPTIONS_VERSION);
inline constexpr git_remote_create_options value_GIT_REMOTE_CREATE_OPTIONS_INIT = GIT_REMOTE_CREATE_OPTIONS_INIT;
inline constexpr auto value_GIT_REMOTE_CREATE_OPTIONS_VERSION = (GIT_REMOTE_CREATE_OPTIONS_VERSION);
inline constexpr git_repository_init_options value_GIT_REPOSITORY_INIT_OPTIONS_INIT = GIT_REPOSITORY_INIT_OPTIONS_INIT;
inline constexpr auto value_GIT_REPOSITORY_INIT_OPTIONS_VERSION = (GIT_REPOSITORY_INIT_OPTIONS_VERSION);
inline constexpr git_revert_options value_GIT_REVERT_OPTIONS_INIT = GIT_REVERT_OPTIONS_INIT;
inline constexpr auto value_GIT_REVERT_OPTIONS_VERSION = (GIT_REVERT_OPTIONS_VERSION);
inline constexpr auto value_GIT_REVPARSE_MERGE_BASE = (GIT_REVPARSE_MERGE_BASE);
inline constexpr auto value_GIT_REVPARSE_RANGE = (GIT_REVPARSE_RANGE);
inline constexpr auto value_GIT_REVPARSE_SINGLE = (GIT_REVPARSE_SINGLE);
inline constexpr git_stash_apply_options value_GIT_STASH_APPLY_OPTIONS_INIT = GIT_STASH_APPLY_OPTIONS_INIT;
inline constexpr auto value_GIT_STASH_APPLY_OPTIONS_VERSION = (GIT_STASH_APPLY_OPTIONS_VERSION);
inline constexpr git_stash_save_options value_GIT_STASH_SAVE_OPTIONS_INIT = GIT_STASH_SAVE_OPTIONS_INIT;
inline constexpr auto value_GIT_STASH_SAVE_OPTIONS_VERSION = (GIT_STASH_SAVE_OPTIONS_VERSION);
inline constexpr git_status_options value_GIT_STATUS_OPTIONS_INIT = GIT_STATUS_OPTIONS_INIT;
inline constexpr auto value_GIT_STATUS_OPTIONS_VERSION = (GIT_STATUS_OPTIONS_VERSION);
inline constexpr auto value_GIT_STATUS_OPT_DEFAULTS = (GIT_STATUS_OPT_DEFAULTS);
inline constexpr auto value_GIT_STREAM_VERSION = (GIT_STREAM_VERSION);
inline constexpr auto value_GIT_SUBMODULE_STATUS__INDEX_FLAGS = (GIT_SUBMODULE_STATUS__INDEX_FLAGS);
inline constexpr auto value_GIT_SUBMODULE_STATUS__IN_FLAGS = (GIT_SUBMODULE_STATUS__IN_FLAGS);
inline constexpr auto value_GIT_SUBMODULE_STATUS__WD_FLAGS = (GIT_SUBMODULE_STATUS__WD_FLAGS);
inline constexpr git_submodule_update_options value_GIT_SUBMODULE_UPDATE_OPTIONS_INIT = GIT_SUBMODULE_UPDATE_OPTIONS_INIT;
inline constexpr auto value_GIT_SUBMODULE_UPDATE_OPTIONS_VERSION = (GIT_SUBMODULE_UPDATE_OPTIONS_VERSION);
inline constexpr git_transport value_GIT_TRANSPORT_INIT = GIT_TRANSPORT_INIT;
inline constexpr auto value_GIT_TRANSPORT_VERSION = (GIT_TRANSPORT_VERSION);
inline constexpr git_worktree_add_options value_GIT_WORKTREE_ADD_OPTIONS_INIT = GIT_WORKTREE_ADD_OPTIONS_INIT;
inline constexpr auto value_GIT_WORKTREE_ADD_OPTIONS_VERSION = (GIT_WORKTREE_ADD_OPTIONS_VERSION);
inline constexpr git_worktree_prune_options value_GIT_WORKTREE_PRUNE_OPTIONS_INIT = GIT_WORKTREE_PRUNE_OPTIONS_INIT;
inline constexpr auto value_GIT_WORKTREE_PRUNE_OPTIONS_VERSION = (GIT_WORKTREE_PRUNE_OPTIONS_VERSION);
inline constexpr const char* value_LIBGIT2_SOVERSION = LIBGIT2_SOVERSION;
inline constexpr const char* value_LIBGIT2_VERSION = LIBGIT2_VERSION;
inline constexpr auto value_LIBGIT2_VERSION_MAJOR = (LIBGIT2_VERSION_MAJOR);
inline constexpr auto value_LIBGIT2_VERSION_MINOR = (LIBGIT2_VERSION_MINOR);
inline constexpr auto value_LIBGIT2_VERSION_NUMBER = (LIBGIT2_VERSION_NUMBER);
inline constexpr auto value_LIBGIT2_VERSION_PATCH = (LIBGIT2_VERSION_PATCH);
inline constexpr const char* value_LIBGIT2_VERSION_PRERELEASE = LIBGIT2_VERSION_PRERELEASE;
inline constexpr auto value_LIBGIT2_VERSION_REVISION = (LIBGIT2_VERSION_REVISION);
inline constexpr auto value_LIBGIT2_VER_MAJOR = (LIBGIT2_VER_MAJOR);
inline constexpr auto value_LIBGIT2_VER_MINOR = (LIBGIT2_VER_MINOR);
inline constexpr auto value_LIBGIT2_VER_PATCH = (LIBGIT2_VER_PATCH);
inline constexpr const char* value_LIBGIT2_VER_PRERELEASE = LIBGIT2_VER_PRERELEASE;
inline constexpr auto value_LIBGIT2_VER_REVISION = (LIBGIT2_VER_REVISION);
using type_git_credtype_t = git_credtype_t;
using type_git_otype = git_otype;
using type_git_ref_t = git_ref_t;
using type_git_reference_normalize_t = git_reference_normalize_t;
using type_git_remote_completion_type = git_remote_completion_type;
}  // namespace mwrap_libgit2_capture

#undef GITERR_CALLBACK
#undef GITERR_CHECKOUT
#undef GITERR_CHERRYPICK
#undef GITERR_CONFIG
#undef GITERR_DESCRIBE
#undef GITERR_FETCHHEAD
#undef GITERR_FILESYSTEM
#undef GITERR_FILTER
#undef GITERR_INDEX
#undef GITERR_INDEXER
#undef GITERR_INVALID
#undef GITERR_MERGE
#undef GITERR_NET
#undef GITERR_NOMEMORY
#undef GITERR_NONE
#undef GITERR_OBJECT
#undef GITERR_ODB
#undef GITERR_OS
#undef GITERR_PATCH
#undef GITERR_REBASE
#undef GITERR_REFERENCE
#undef GITERR_REGEX
#undef GITERR_REPOSITORY
#undef GITERR_REVERT
#undef GITERR_SHA1
#undef GITERR_SSH
#undef GITERR_SSL
#undef GITERR_STASH
#undef GITERR_SUBMODULE
#undef GITERR_TAG
#undef GITERR_THREAD
#undef GITERR_TREE
#undef GITERR_WORKTREE
#undef GITERR_ZLIB
#undef GIT_APPLY_OPTIONS_INIT
#undef GIT_APPLY_OPTIONS_VERSION
#undef GIT_ATTR_CHECK_FILE_THEN_INDEX
#undef GIT_ATTR_CHECK_INCLUDE_COMMIT
#undef GIT_ATTR_CHECK_INCLUDE_HEAD
#undef GIT_ATTR_CHECK_INDEX_ONLY
#undef GIT_ATTR_CHECK_INDEX_THEN_FILE
#undef GIT_ATTR_CHECK_NO_SYSTEM
#undef GIT_ATTR_FALSE_T
#undef GIT_ATTR_OPTIONS_INIT
#undef GIT_ATTR_OPTIONS_VERSION
#undef GIT_ATTR_TRUE_T
#undef GIT_ATTR_UNSPECIFIED_T
#undef GIT_ATTR_VALUE_T
#undef GIT_BLAME_OPTIONS_INIT
#undef GIT_BLAME_OPTIONS_VERSION
#undef GIT_BLOB_FILTER_ATTTRIBUTES_FROM_HEAD
#undef GIT_BLOB_FILTER_OPTIONS_INIT
#undef GIT_BLOB_FILTER_OPTIONS_VERSION
#undef GIT_BUF_INIT
#undef GIT_CHECKOUT_OPTIONS_INIT
#undef GIT_CHECKOUT_OPTIONS_VERSION
#undef GIT_CHERRYPICK_OPTIONS_INIT
#undef GIT_CHERRYPICK_OPTIONS_VERSION
#undef GIT_CLONE_OPTIONS_INIT
#undef GIT_CLONE_OPTIONS_VERSION
#undef GIT_COMMIT_CREATE_OPTIONS_INIT
#undef GIT_COMMIT_CREATE_OPTIONS_VERSION
#undef GIT_COMMIT_GRAPH_OPEN_OPTIONS_INIT
#undef GIT_COMMIT_GRAPH_OPEN_OPTIONS_VERSION
#undef GIT_COMMIT_GRAPH_WRITER_OPTIONS_INIT
#undef GIT_COMMIT_GRAPH_WRITER_OPTIONS_VERSION
#undef GIT_CONFIG_BACKEND_INIT
#undef GIT_CONFIG_BACKEND_MEMORY_OPTIONS_INIT
#undef GIT_CONFIG_BACKEND_MEMORY_OPTIONS_VERSION
#undef GIT_CONFIG_BACKEND_VERSION
#undef GIT_CREDTYPE_DEFAULT
#undef GIT_CREDTYPE_SSH_CUSTOM
#undef GIT_CREDTYPE_SSH_INTERACTIVE
#undef GIT_CREDTYPE_SSH_KEY
#undef GIT_CREDTYPE_SSH_MEMORY
#undef GIT_CREDTYPE_USERNAME
#undef GIT_CREDTYPE_USERPASS_PLAINTEXT
#undef GIT_CVAR_FALSE
#undef GIT_CVAR_INT32
#undef GIT_CVAR_STRING
#undef GIT_CVAR_TRUE
#undef GIT_DEFAULT_PORT
#undef GIT_DESCRIBE_DEFAULT_ABBREVIATED_SIZE
#undef GIT_DESCRIBE_DEFAULT_MAX_CANDIDATES_TAGS
#undef GIT_DESCRIBE_FORMAT_OPTIONS_INIT
#undef GIT_DESCRIBE_FORMAT_OPTIONS_VERSION
#undef GIT_DESCRIBE_OPTIONS_INIT
#undef GIT_DESCRIBE_OPTIONS_VERSION
#undef GIT_DIFF_FIND_OPTIONS_INIT
#undef GIT_DIFF_FIND_OPTIONS_VERSION
#undef GIT_DIFF_FORMAT_EMAIL_OPTIONS_INIT
#undef GIT_DIFF_FORMAT_EMAIL_OPTIONS_VERSION
#undef GIT_DIFF_HUNK_HEADER_SIZE
#undef GIT_DIFF_OPTIONS_INIT
#undef GIT_DIFF_OPTIONS_VERSION
#undef GIT_DIFF_PARSE_OPTIONS_INIT
#undef GIT_DIFF_PARSE_OPTIONS_VERSION
#undef GIT_DIFF_PATCHID_OPTIONS_INIT
#undef GIT_DIFF_PATCHID_OPTIONS_VERSION
#undef GIT_DIFF_PERFDATA_INIT
#undef GIT_DIFF_PERFDATA_VERSION
#undef GIT_EMAIL_CREATE_OPTIONS_INIT
#undef GIT_EMAIL_CREATE_OPTIONS_VERSION
#undef GIT_ERROR_SHA1
#undef GIT_FETCH_OPTIONS_INIT
#undef GIT_FETCH_OPTIONS_VERSION
#undef GIT_FILTER_CRLF
#undef GIT_FILTER_CRLF_PRIORITY
#undef GIT_FILTER_DRIVER_PRIORITY
#undef GIT_FILTER_IDENT
#undef GIT_FILTER_IDENT_PRIORITY
#undef GIT_FILTER_INIT
#undef GIT_FILTER_OPTIONS_INIT
#undef GIT_FILTER_OPTIONS_VERSION
#undef GIT_FILTER_VERSION
#undef GIT_IDXENTRY_ADDED
#undef GIT_IDXENTRY_CONFLICTED
#undef GIT_IDXENTRY_EXTENDED
#undef GIT_IDXENTRY_EXTENDED2
#undef GIT_IDXENTRY_EXTENDED_FLAGS
#undef GIT_IDXENTRY_HASHED
#undef GIT_IDXENTRY_INTENT_TO_ADD
#undef GIT_IDXENTRY_NAMEMASK
#undef GIT_IDXENTRY_NEW_SKIP_WORKTREE
#undef GIT_IDXENTRY_REMOVE
#undef GIT_IDXENTRY_SKIP_WORKTREE
#undef GIT_IDXENTRY_STAGEMASK
#undef GIT_IDXENTRY_STAGESHIFT
#undef GIT_IDXENTRY_UNHASHED
#undef GIT_IDXENTRY_UNPACKED
#undef GIT_IDXENTRY_UPDATE
#undef GIT_IDXENTRY_UPTODATE
#undef GIT_IDXENTRY_VALID
#undef GIT_IDXENTRY_WT_REMOVE
#undef GIT_INDEXCAP_FROM_OWNER
#undef GIT_INDEXCAP_IGNORE_CASE
#undef GIT_INDEXCAP_NO_FILEMODE
#undef GIT_INDEXCAP_NO_SYMLINKS
#undef GIT_INDEXER_OPTIONS_INIT
#undef GIT_INDEXER_OPTIONS_VERSION
#undef GIT_INDEX_ENTRY_NAMEMASK
#undef GIT_INDEX_ENTRY_STAGEMASK
#undef GIT_INDEX_ENTRY_STAGESHIFT
#undef GIT_MERGE_CONFLICT_MARKER_SIZE
#undef GIT_MERGE_DRIVER_BINARY
#undef GIT_MERGE_DRIVER_TEXT
#undef GIT_MERGE_DRIVER_UNION
#undef GIT_MERGE_DRIVER_VERSION
#undef GIT_MERGE_FILE_INPUT_INIT
#undef GIT_MERGE_FILE_INPUT_VERSION
#undef GIT_MERGE_FILE_OPTIONS_INIT
#undef GIT_MERGE_FILE_OPTIONS_VERSION
#undef GIT_MERGE_OPTIONS_INIT
#undef GIT_MERGE_OPTIONS_VERSION
#undef GIT_MIDX_WRITER_OPTIONS_INIT
#undef GIT_MIDX_WRITER_OPTIONS_VERSION
#undef GIT_OBJECT_SIZE_MAX
#undef GIT_OBJ_ANY
#undef GIT_OBJ_BAD
#undef GIT_OBJ_BLOB
#undef GIT_OBJ_COMMIT
#undef GIT_OBJ_OFS_DELTA
#undef GIT_OBJ_REF_DELTA
#undef GIT_OBJ_TAG
#undef GIT_OBJ_TREE
#undef GIT_OBJ__EXT1
#undef GIT_OBJ__EXT2
#undef GIT_ODB_BACKEND_INIT
#undef GIT_ODB_BACKEND_LOOSE_OPTIONS_INIT
#undef GIT_ODB_BACKEND_LOOSE_OPTIONS_VERSION
#undef GIT_ODB_BACKEND_PACK_OPTIONS_INIT
#undef GIT_ODB_BACKEND_PACK_OPTIONS_VERSION
#undef GIT_ODB_BACKEND_VERSION
#undef GIT_ODB_OPTIONS_INIT
#undef GIT_ODB_OPTIONS_VERSION
#undef GIT_OID_DEFAULT
#undef GIT_OID_HEXSZ
#undef GIT_OID_HEX_ZERO
#undef GIT_OID_MAX_HEXSIZE
#undef GIT_OID_MAX_SIZE
#undef GIT_OID_MINPREFIXLEN
#undef GIT_OID_RAWSZ
#undef GIT_OID_SHA1_HEXSIZE
#undef GIT_OID_SHA1_HEXZERO
#undef GIT_OID_SHA1_SIZE
#undef GIT_OID_SHA1_ZERO
#undef GIT_PATH_LIST_SEPARATOR
#undef GIT_PATH_MAX
#undef GIT_PROXY_OPTIONS_INIT
#undef GIT_PROXY_OPTIONS_VERSION
#undef GIT_PUSH_OPTIONS_INIT
#undef GIT_PUSH_OPTIONS_VERSION
#undef GIT_REBASE_NO_OPERATION
#undef GIT_REBASE_OPTIONS_INIT
#undef GIT_REBASE_OPTIONS_VERSION
#undef GIT_REFDB_BACKEND_INIT
#undef GIT_REFDB_BACKEND_VERSION
#undef GIT_REF_FORMAT_ALLOW_ONELEVEL
#undef GIT_REF_FORMAT_NORMAL
#undef GIT_REF_FORMAT_REFSPEC_PATTERN
#undef GIT_REF_FORMAT_REFSPEC_SHORTHAND
#undef GIT_REF_INVALID
#undef GIT_REF_LISTALL
#undef GIT_REF_OID
#undef GIT_REF_SYMBOLIC
#undef GIT_REMOTE_CALLBACKS_INIT
#undef GIT_REMOTE_CALLBACKS_VERSION
#undef GIT_REMOTE_CONNECT_OPTIONS_INIT
#undef GIT_REMOTE_CONNECT_OPTIONS_VERSION
#undef GIT_REMOTE_CREATE_OPTIONS_INIT
#undef GIT_REMOTE_CREATE_OPTIONS_VERSION
#undef GIT_REPOSITORY_INIT_OPTIONS_INIT
#undef GIT_REPOSITORY_INIT_OPTIONS_VERSION
#undef GIT_REVERT_OPTIONS_INIT
#undef GIT_REVERT_OPTIONS_VERSION
#undef GIT_REVPARSE_MERGE_BASE
#undef GIT_REVPARSE_RANGE
#undef GIT_REVPARSE_SINGLE
#undef GIT_STASH_APPLY_OPTIONS_INIT
#undef GIT_STASH_APPLY_OPTIONS_VERSION
#undef GIT_STASH_SAVE_OPTIONS_INIT
#undef GIT_STASH_SAVE_OPTIONS_VERSION
#undef GIT_STATUS_OPTIONS_INIT
#undef GIT_STATUS_OPTIONS_VERSION
#undef GIT_STATUS_OPT_DEFAULTS
#undef GIT_STREAM_VERSION
#undef GIT_SUBMODULE_STATUS__INDEX_FLAGS
#undef GIT_SUBMODULE_STATUS__IN_FLAGS
#undef GIT_SUBMODULE_STATUS__WD_FLAGS
#undef GIT_SUBMODULE_UPDATE_OPTIONS_INIT
#undef GIT_SUBMODULE_UPDATE_OPTIONS_VERSION
#undef GIT_TRANSPORT_INIT
#undef GIT_TRANSPORT_VERSION
#undef GIT_WORKTREE_ADD_OPTIONS_INIT
#undef GIT_WORKTREE_ADD_OPTIONS_VERSION
#undef GIT_WORKTREE_PRUNE_OPTIONS_INIT
#undef GIT_WORKTREE_PRUNE_OPTIONS_VERSION
#undef LIBGIT2_SOVERSION
#undef LIBGIT2_VERSION
#undef LIBGIT2_VERSION_MAJOR
#undef LIBGIT2_VERSION_MINOR
#undef LIBGIT2_VERSION_NUMBER
#undef LIBGIT2_VERSION_PATCH
#undef LIBGIT2_VERSION_PRERELEASE
#undef LIBGIT2_VERSION_REVISION
#undef LIBGIT2_VER_MAJOR
#undef LIBGIT2_VER_MINOR
#undef LIBGIT2_VER_PATCH
#undef LIBGIT2_VER_PRERELEASE
#undef LIBGIT2_VER_REVISION
#undef git_credtype_t
#undef git_otype
#undef git_ref_t
#undef git_reference_normalize_t
#undef git_remote_completion_type
#undef GIT_ATTR_IS_TRUE
#undef GIT_ATTR_IS_FALSE
#undef GIT_ATTR_IS_UNSPECIFIED
#undef GIT_ATTR_HAS_VALUE
#undef GIT_ATTR_TRUE
#undef GIT_ATTR_FALSE
#undef GIT_ATTR_UNSPECIFIED
#undef GIT_BUF_INIT_CONST
#undef GIT_INDEX_ENTRY_STAGE
#undef GIT_INDEX_ENTRY_STAGE_SET
#undef GIT_IDXENTRY_STAGE
#undef GIT_IDXENTRY_STAGE_SET
#undef GIT_SUBMODULE_STATUS_IS_UNMODIFIED
#undef GIT_SUBMODULE_STATUS_IS_INDEX_UNMODIFIED
#undef GIT_SUBMODULE_STATUS_IS_WD_UNMODIFIED
#undef GIT_SUBMODULE_STATUS_IS_WD_DIRTY
#undef LIBGIT2_VERSION_CHECK

export module mcpplibs.mwrap.libgit2.macros;

export namespace mcpplibs::mwrap::libgit2::macros {
inline constexpr auto GITERR_CALLBACK = mwrap_libgit2_capture::value_GITERR_CALLBACK;
inline constexpr auto GITERR_CHECKOUT = mwrap_libgit2_capture::value_GITERR_CHECKOUT;
inline constexpr auto GITERR_CHERRYPICK = mwrap_libgit2_capture::value_GITERR_CHERRYPICK;
inline constexpr auto GITERR_CONFIG = mwrap_libgit2_capture::value_GITERR_CONFIG;
inline constexpr auto GITERR_DESCRIBE = mwrap_libgit2_capture::value_GITERR_DESCRIBE;
inline constexpr auto GITERR_FETCHHEAD = mwrap_libgit2_capture::value_GITERR_FETCHHEAD;
inline constexpr auto GITERR_FILESYSTEM = mwrap_libgit2_capture::value_GITERR_FILESYSTEM;
inline constexpr auto GITERR_FILTER = mwrap_libgit2_capture::value_GITERR_FILTER;
inline constexpr auto GITERR_INDEX = mwrap_libgit2_capture::value_GITERR_INDEX;
inline constexpr auto GITERR_INDEXER = mwrap_libgit2_capture::value_GITERR_INDEXER;
inline constexpr auto GITERR_INVALID = mwrap_libgit2_capture::value_GITERR_INVALID;
inline constexpr auto GITERR_MERGE = mwrap_libgit2_capture::value_GITERR_MERGE;
inline constexpr auto GITERR_NET = mwrap_libgit2_capture::value_GITERR_NET;
inline constexpr auto GITERR_NOMEMORY = mwrap_libgit2_capture::value_GITERR_NOMEMORY;
inline constexpr auto GITERR_NONE = mwrap_libgit2_capture::value_GITERR_NONE;
inline constexpr auto GITERR_OBJECT = mwrap_libgit2_capture::value_GITERR_OBJECT;
inline constexpr auto GITERR_ODB = mwrap_libgit2_capture::value_GITERR_ODB;
inline constexpr auto GITERR_OS = mwrap_libgit2_capture::value_GITERR_OS;
inline constexpr auto GITERR_PATCH = mwrap_libgit2_capture::value_GITERR_PATCH;
inline constexpr auto GITERR_REBASE = mwrap_libgit2_capture::value_GITERR_REBASE;
inline constexpr auto GITERR_REFERENCE = mwrap_libgit2_capture::value_GITERR_REFERENCE;
inline constexpr auto GITERR_REGEX = mwrap_libgit2_capture::value_GITERR_REGEX;
inline constexpr auto GITERR_REPOSITORY = mwrap_libgit2_capture::value_GITERR_REPOSITORY;
inline constexpr auto GITERR_REVERT = mwrap_libgit2_capture::value_GITERR_REVERT;
inline constexpr auto GITERR_SHA1 = mwrap_libgit2_capture::value_GITERR_SHA1;
inline constexpr auto GITERR_SSH = mwrap_libgit2_capture::value_GITERR_SSH;
inline constexpr auto GITERR_SSL = mwrap_libgit2_capture::value_GITERR_SSL;
inline constexpr auto GITERR_STASH = mwrap_libgit2_capture::value_GITERR_STASH;
inline constexpr auto GITERR_SUBMODULE = mwrap_libgit2_capture::value_GITERR_SUBMODULE;
inline constexpr auto GITERR_TAG = mwrap_libgit2_capture::value_GITERR_TAG;
inline constexpr auto GITERR_THREAD = mwrap_libgit2_capture::value_GITERR_THREAD;
inline constexpr auto GITERR_TREE = mwrap_libgit2_capture::value_GITERR_TREE;
inline constexpr auto GITERR_WORKTREE = mwrap_libgit2_capture::value_GITERR_WORKTREE;
inline constexpr auto GITERR_ZLIB = mwrap_libgit2_capture::value_GITERR_ZLIB;
inline constexpr auto GIT_APPLY_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_APPLY_OPTIONS_INIT;
inline constexpr auto GIT_APPLY_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_APPLY_OPTIONS_VERSION;
inline constexpr auto GIT_ATTR_CHECK_FILE_THEN_INDEX = mwrap_libgit2_capture::value_GIT_ATTR_CHECK_FILE_THEN_INDEX;
inline constexpr auto GIT_ATTR_CHECK_INCLUDE_COMMIT = mwrap_libgit2_capture::value_GIT_ATTR_CHECK_INCLUDE_COMMIT;
inline constexpr auto GIT_ATTR_CHECK_INCLUDE_HEAD = mwrap_libgit2_capture::value_GIT_ATTR_CHECK_INCLUDE_HEAD;
inline constexpr auto GIT_ATTR_CHECK_INDEX_ONLY = mwrap_libgit2_capture::value_GIT_ATTR_CHECK_INDEX_ONLY;
inline constexpr auto GIT_ATTR_CHECK_INDEX_THEN_FILE = mwrap_libgit2_capture::value_GIT_ATTR_CHECK_INDEX_THEN_FILE;
inline constexpr auto GIT_ATTR_CHECK_NO_SYSTEM = mwrap_libgit2_capture::value_GIT_ATTR_CHECK_NO_SYSTEM;
inline constexpr auto GIT_ATTR_FALSE_T = mwrap_libgit2_capture::value_GIT_ATTR_FALSE_T;
inline constexpr auto GIT_ATTR_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_ATTR_OPTIONS_INIT;
inline constexpr auto GIT_ATTR_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_ATTR_OPTIONS_VERSION;
inline constexpr auto GIT_ATTR_TRUE_T = mwrap_libgit2_capture::value_GIT_ATTR_TRUE_T;
inline constexpr auto GIT_ATTR_UNSPECIFIED_T = mwrap_libgit2_capture::value_GIT_ATTR_UNSPECIFIED_T;
inline constexpr auto GIT_ATTR_VALUE_T = mwrap_libgit2_capture::value_GIT_ATTR_VALUE_T;
inline constexpr auto GIT_BLAME_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_BLAME_OPTIONS_INIT;
inline constexpr auto GIT_BLAME_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_BLAME_OPTIONS_VERSION;
inline constexpr auto GIT_BLOB_FILTER_ATTTRIBUTES_FROM_HEAD = mwrap_libgit2_capture::value_GIT_BLOB_FILTER_ATTTRIBUTES_FROM_HEAD;
inline constexpr auto GIT_BLOB_FILTER_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_BLOB_FILTER_OPTIONS_INIT;
inline constexpr auto GIT_BLOB_FILTER_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_BLOB_FILTER_OPTIONS_VERSION;
inline constexpr auto GIT_BUF_INIT = mwrap_libgit2_capture::value_GIT_BUF_INIT;
inline constexpr auto GIT_CHECKOUT_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_CHECKOUT_OPTIONS_INIT;
inline constexpr auto GIT_CHECKOUT_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_CHECKOUT_OPTIONS_VERSION;
inline constexpr auto GIT_CHERRYPICK_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_CHERRYPICK_OPTIONS_INIT;
inline constexpr auto GIT_CHERRYPICK_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_CHERRYPICK_OPTIONS_VERSION;
inline constexpr auto GIT_CLONE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_CLONE_OPTIONS_INIT;
inline constexpr auto GIT_CLONE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_CLONE_OPTIONS_VERSION;
inline constexpr auto GIT_COMMIT_CREATE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_COMMIT_CREATE_OPTIONS_INIT;
inline constexpr auto GIT_COMMIT_CREATE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_COMMIT_CREATE_OPTIONS_VERSION;
inline constexpr auto GIT_COMMIT_GRAPH_OPEN_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_COMMIT_GRAPH_OPEN_OPTIONS_INIT;
inline constexpr auto GIT_COMMIT_GRAPH_OPEN_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_COMMIT_GRAPH_OPEN_OPTIONS_VERSION;
inline constexpr auto GIT_COMMIT_GRAPH_WRITER_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_COMMIT_GRAPH_WRITER_OPTIONS_INIT;
inline constexpr auto GIT_COMMIT_GRAPH_WRITER_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_COMMIT_GRAPH_WRITER_OPTIONS_VERSION;
inline constexpr auto GIT_CONFIG_BACKEND_INIT = mwrap_libgit2_capture::value_GIT_CONFIG_BACKEND_INIT;
inline constexpr auto GIT_CONFIG_BACKEND_MEMORY_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_CONFIG_BACKEND_MEMORY_OPTIONS_INIT;
inline constexpr auto GIT_CONFIG_BACKEND_MEMORY_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_CONFIG_BACKEND_MEMORY_OPTIONS_VERSION;
inline constexpr auto GIT_CONFIG_BACKEND_VERSION = mwrap_libgit2_capture::value_GIT_CONFIG_BACKEND_VERSION;
inline constexpr auto GIT_CREDTYPE_DEFAULT = mwrap_libgit2_capture::value_GIT_CREDTYPE_DEFAULT;
inline constexpr auto GIT_CREDTYPE_SSH_CUSTOM = mwrap_libgit2_capture::value_GIT_CREDTYPE_SSH_CUSTOM;
inline constexpr auto GIT_CREDTYPE_SSH_INTERACTIVE = mwrap_libgit2_capture::value_GIT_CREDTYPE_SSH_INTERACTIVE;
inline constexpr auto GIT_CREDTYPE_SSH_KEY = mwrap_libgit2_capture::value_GIT_CREDTYPE_SSH_KEY;
inline constexpr auto GIT_CREDTYPE_SSH_MEMORY = mwrap_libgit2_capture::value_GIT_CREDTYPE_SSH_MEMORY;
inline constexpr auto GIT_CREDTYPE_USERNAME = mwrap_libgit2_capture::value_GIT_CREDTYPE_USERNAME;
inline constexpr auto GIT_CREDTYPE_USERPASS_PLAINTEXT = mwrap_libgit2_capture::value_GIT_CREDTYPE_USERPASS_PLAINTEXT;
inline constexpr auto GIT_CVAR_FALSE = mwrap_libgit2_capture::value_GIT_CVAR_FALSE;
inline constexpr auto GIT_CVAR_INT32 = mwrap_libgit2_capture::value_GIT_CVAR_INT32;
inline constexpr auto GIT_CVAR_STRING = mwrap_libgit2_capture::value_GIT_CVAR_STRING;
inline constexpr auto GIT_CVAR_TRUE = mwrap_libgit2_capture::value_GIT_CVAR_TRUE;
inline constexpr auto GIT_DEFAULT_PORT = mwrap_libgit2_capture::value_GIT_DEFAULT_PORT;
inline constexpr auto GIT_DESCRIBE_DEFAULT_ABBREVIATED_SIZE = mwrap_libgit2_capture::value_GIT_DESCRIBE_DEFAULT_ABBREVIATED_SIZE;
inline constexpr auto GIT_DESCRIBE_DEFAULT_MAX_CANDIDATES_TAGS = mwrap_libgit2_capture::value_GIT_DESCRIBE_DEFAULT_MAX_CANDIDATES_TAGS;
inline constexpr auto GIT_DESCRIBE_FORMAT_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_DESCRIBE_FORMAT_OPTIONS_INIT;
inline constexpr auto GIT_DESCRIBE_FORMAT_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_DESCRIBE_FORMAT_OPTIONS_VERSION;
inline constexpr auto GIT_DESCRIBE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_DESCRIBE_OPTIONS_INIT;
inline constexpr auto GIT_DESCRIBE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_DESCRIBE_OPTIONS_VERSION;
inline constexpr auto GIT_DIFF_FIND_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_DIFF_FIND_OPTIONS_INIT;
inline constexpr auto GIT_DIFF_FIND_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_DIFF_FIND_OPTIONS_VERSION;
inline constexpr auto GIT_DIFF_FORMAT_EMAIL_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_DIFF_FORMAT_EMAIL_OPTIONS_INIT;
inline constexpr auto GIT_DIFF_FORMAT_EMAIL_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_DIFF_FORMAT_EMAIL_OPTIONS_VERSION;
inline constexpr auto GIT_DIFF_HUNK_HEADER_SIZE = mwrap_libgit2_capture::value_GIT_DIFF_HUNK_HEADER_SIZE;
inline constexpr auto GIT_DIFF_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_DIFF_OPTIONS_INIT;
inline constexpr auto GIT_DIFF_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_DIFF_OPTIONS_VERSION;
inline constexpr auto GIT_DIFF_PARSE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_DIFF_PARSE_OPTIONS_INIT;
inline constexpr auto GIT_DIFF_PARSE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_DIFF_PARSE_OPTIONS_VERSION;
inline constexpr auto GIT_DIFF_PATCHID_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_DIFF_PATCHID_OPTIONS_INIT;
inline constexpr auto GIT_DIFF_PATCHID_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_DIFF_PATCHID_OPTIONS_VERSION;
inline constexpr auto GIT_DIFF_PERFDATA_INIT = mwrap_libgit2_capture::value_GIT_DIFF_PERFDATA_INIT;
inline constexpr auto GIT_DIFF_PERFDATA_VERSION = mwrap_libgit2_capture::value_GIT_DIFF_PERFDATA_VERSION;
inline constexpr auto GIT_EMAIL_CREATE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_EMAIL_CREATE_OPTIONS_INIT;
inline constexpr auto GIT_EMAIL_CREATE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_EMAIL_CREATE_OPTIONS_VERSION;
inline constexpr auto GIT_ERROR_SHA1 = mwrap_libgit2_capture::value_GIT_ERROR_SHA1;
inline constexpr auto GIT_FETCH_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_FETCH_OPTIONS_INIT;
inline constexpr auto GIT_FETCH_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_FETCH_OPTIONS_VERSION;
inline constexpr auto GIT_FILTER_CRLF = mwrap_libgit2_capture::value_GIT_FILTER_CRLF;
inline constexpr auto GIT_FILTER_CRLF_PRIORITY = mwrap_libgit2_capture::value_GIT_FILTER_CRLF_PRIORITY;
inline constexpr auto GIT_FILTER_DRIVER_PRIORITY = mwrap_libgit2_capture::value_GIT_FILTER_DRIVER_PRIORITY;
inline constexpr auto GIT_FILTER_IDENT = mwrap_libgit2_capture::value_GIT_FILTER_IDENT;
inline constexpr auto GIT_FILTER_IDENT_PRIORITY = mwrap_libgit2_capture::value_GIT_FILTER_IDENT_PRIORITY;
inline constexpr auto GIT_FILTER_INIT = mwrap_libgit2_capture::value_GIT_FILTER_INIT;
inline constexpr auto GIT_FILTER_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_FILTER_OPTIONS_INIT;
inline constexpr auto GIT_FILTER_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_FILTER_OPTIONS_VERSION;
inline constexpr auto GIT_FILTER_VERSION = mwrap_libgit2_capture::value_GIT_FILTER_VERSION;
inline constexpr auto GIT_IDXENTRY_ADDED = mwrap_libgit2_capture::value_GIT_IDXENTRY_ADDED;
inline constexpr auto GIT_IDXENTRY_CONFLICTED = mwrap_libgit2_capture::value_GIT_IDXENTRY_CONFLICTED;
inline constexpr auto GIT_IDXENTRY_EXTENDED = mwrap_libgit2_capture::value_GIT_IDXENTRY_EXTENDED;
inline constexpr auto GIT_IDXENTRY_EXTENDED2 = mwrap_libgit2_capture::value_GIT_IDXENTRY_EXTENDED2;
inline constexpr auto GIT_IDXENTRY_EXTENDED_FLAGS = mwrap_libgit2_capture::value_GIT_IDXENTRY_EXTENDED_FLAGS;
inline constexpr auto GIT_IDXENTRY_HASHED = mwrap_libgit2_capture::value_GIT_IDXENTRY_HASHED;
inline constexpr auto GIT_IDXENTRY_INTENT_TO_ADD = mwrap_libgit2_capture::value_GIT_IDXENTRY_INTENT_TO_ADD;
inline constexpr auto GIT_IDXENTRY_NAMEMASK = mwrap_libgit2_capture::value_GIT_IDXENTRY_NAMEMASK;
inline constexpr auto GIT_IDXENTRY_NEW_SKIP_WORKTREE = mwrap_libgit2_capture::value_GIT_IDXENTRY_NEW_SKIP_WORKTREE;
inline constexpr auto GIT_IDXENTRY_REMOVE = mwrap_libgit2_capture::value_GIT_IDXENTRY_REMOVE;
inline constexpr auto GIT_IDXENTRY_SKIP_WORKTREE = mwrap_libgit2_capture::value_GIT_IDXENTRY_SKIP_WORKTREE;
inline constexpr auto GIT_IDXENTRY_STAGEMASK = mwrap_libgit2_capture::value_GIT_IDXENTRY_STAGEMASK;
inline constexpr auto GIT_IDXENTRY_STAGESHIFT = mwrap_libgit2_capture::value_GIT_IDXENTRY_STAGESHIFT;
inline constexpr auto GIT_IDXENTRY_UNHASHED = mwrap_libgit2_capture::value_GIT_IDXENTRY_UNHASHED;
inline constexpr auto GIT_IDXENTRY_UNPACKED = mwrap_libgit2_capture::value_GIT_IDXENTRY_UNPACKED;
inline constexpr auto GIT_IDXENTRY_UPDATE = mwrap_libgit2_capture::value_GIT_IDXENTRY_UPDATE;
inline constexpr auto GIT_IDXENTRY_UPTODATE = mwrap_libgit2_capture::value_GIT_IDXENTRY_UPTODATE;
inline constexpr auto GIT_IDXENTRY_VALID = mwrap_libgit2_capture::value_GIT_IDXENTRY_VALID;
inline constexpr auto GIT_IDXENTRY_WT_REMOVE = mwrap_libgit2_capture::value_GIT_IDXENTRY_WT_REMOVE;
inline constexpr auto GIT_INDEXCAP_FROM_OWNER = mwrap_libgit2_capture::value_GIT_INDEXCAP_FROM_OWNER;
inline constexpr auto GIT_INDEXCAP_IGNORE_CASE = mwrap_libgit2_capture::value_GIT_INDEXCAP_IGNORE_CASE;
inline constexpr auto GIT_INDEXCAP_NO_FILEMODE = mwrap_libgit2_capture::value_GIT_INDEXCAP_NO_FILEMODE;
inline constexpr auto GIT_INDEXCAP_NO_SYMLINKS = mwrap_libgit2_capture::value_GIT_INDEXCAP_NO_SYMLINKS;
inline constexpr auto GIT_INDEXER_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_INDEXER_OPTIONS_INIT;
inline constexpr auto GIT_INDEXER_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_INDEXER_OPTIONS_VERSION;
inline constexpr auto GIT_INDEX_ENTRY_NAMEMASK = mwrap_libgit2_capture::value_GIT_INDEX_ENTRY_NAMEMASK;
inline constexpr auto GIT_INDEX_ENTRY_STAGEMASK = mwrap_libgit2_capture::value_GIT_INDEX_ENTRY_STAGEMASK;
inline constexpr auto GIT_INDEX_ENTRY_STAGESHIFT = mwrap_libgit2_capture::value_GIT_INDEX_ENTRY_STAGESHIFT;
inline constexpr auto GIT_MERGE_CONFLICT_MARKER_SIZE = mwrap_libgit2_capture::value_GIT_MERGE_CONFLICT_MARKER_SIZE;
inline constexpr auto GIT_MERGE_DRIVER_BINARY = mwrap_libgit2_capture::value_GIT_MERGE_DRIVER_BINARY;
inline constexpr auto GIT_MERGE_DRIVER_TEXT = mwrap_libgit2_capture::value_GIT_MERGE_DRIVER_TEXT;
inline constexpr auto GIT_MERGE_DRIVER_UNION = mwrap_libgit2_capture::value_GIT_MERGE_DRIVER_UNION;
inline constexpr auto GIT_MERGE_DRIVER_VERSION = mwrap_libgit2_capture::value_GIT_MERGE_DRIVER_VERSION;
inline constexpr auto GIT_MERGE_FILE_INPUT_INIT = mwrap_libgit2_capture::value_GIT_MERGE_FILE_INPUT_INIT;
inline constexpr auto GIT_MERGE_FILE_INPUT_VERSION = mwrap_libgit2_capture::value_GIT_MERGE_FILE_INPUT_VERSION;
inline constexpr auto GIT_MERGE_FILE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_MERGE_FILE_OPTIONS_INIT;
inline constexpr auto GIT_MERGE_FILE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_MERGE_FILE_OPTIONS_VERSION;
inline constexpr auto GIT_MERGE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_MERGE_OPTIONS_INIT;
inline constexpr auto GIT_MERGE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_MERGE_OPTIONS_VERSION;
inline constexpr auto GIT_MIDX_WRITER_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_MIDX_WRITER_OPTIONS_INIT;
inline constexpr auto GIT_MIDX_WRITER_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_MIDX_WRITER_OPTIONS_VERSION;
inline constexpr auto GIT_OBJECT_SIZE_MAX = mwrap_libgit2_capture::value_GIT_OBJECT_SIZE_MAX;
inline constexpr auto GIT_OBJ_ANY = mwrap_libgit2_capture::value_GIT_OBJ_ANY;
inline constexpr auto GIT_OBJ_BAD = mwrap_libgit2_capture::value_GIT_OBJ_BAD;
inline constexpr auto GIT_OBJ_BLOB = mwrap_libgit2_capture::value_GIT_OBJ_BLOB;
inline constexpr auto GIT_OBJ_COMMIT = mwrap_libgit2_capture::value_GIT_OBJ_COMMIT;
inline constexpr auto GIT_OBJ_OFS_DELTA = mwrap_libgit2_capture::value_GIT_OBJ_OFS_DELTA;
inline constexpr auto GIT_OBJ_REF_DELTA = mwrap_libgit2_capture::value_GIT_OBJ_REF_DELTA;
inline constexpr auto GIT_OBJ_TAG = mwrap_libgit2_capture::value_GIT_OBJ_TAG;
inline constexpr auto GIT_OBJ_TREE = mwrap_libgit2_capture::value_GIT_OBJ_TREE;
inline constexpr auto GIT_OBJ__EXT1 = mwrap_libgit2_capture::value_GIT_OBJ__EXT1;
inline constexpr auto GIT_OBJ__EXT2 = mwrap_libgit2_capture::value_GIT_OBJ__EXT2;
inline constexpr auto GIT_ODB_BACKEND_INIT = mwrap_libgit2_capture::value_GIT_ODB_BACKEND_INIT;
inline constexpr auto GIT_ODB_BACKEND_LOOSE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_ODB_BACKEND_LOOSE_OPTIONS_INIT;
inline constexpr auto GIT_ODB_BACKEND_LOOSE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_ODB_BACKEND_LOOSE_OPTIONS_VERSION;
inline constexpr auto GIT_ODB_BACKEND_PACK_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_ODB_BACKEND_PACK_OPTIONS_INIT;
inline constexpr auto GIT_ODB_BACKEND_PACK_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_ODB_BACKEND_PACK_OPTIONS_VERSION;
inline constexpr auto GIT_ODB_BACKEND_VERSION = mwrap_libgit2_capture::value_GIT_ODB_BACKEND_VERSION;
inline constexpr auto GIT_ODB_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_ODB_OPTIONS_INIT;
inline constexpr auto GIT_ODB_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_ODB_OPTIONS_VERSION;
inline constexpr auto GIT_OID_DEFAULT = mwrap_libgit2_capture::value_GIT_OID_DEFAULT;
inline constexpr auto GIT_OID_HEXSZ = mwrap_libgit2_capture::value_GIT_OID_HEXSZ;
inline constexpr auto GIT_OID_HEX_ZERO = mwrap_libgit2_capture::value_GIT_OID_HEX_ZERO;
inline constexpr auto GIT_OID_MAX_HEXSIZE = mwrap_libgit2_capture::value_GIT_OID_MAX_HEXSIZE;
inline constexpr auto GIT_OID_MAX_SIZE = mwrap_libgit2_capture::value_GIT_OID_MAX_SIZE;
inline constexpr auto GIT_OID_MINPREFIXLEN = mwrap_libgit2_capture::value_GIT_OID_MINPREFIXLEN;
inline constexpr auto GIT_OID_RAWSZ = mwrap_libgit2_capture::value_GIT_OID_RAWSZ;
inline constexpr auto GIT_OID_SHA1_HEXSIZE = mwrap_libgit2_capture::value_GIT_OID_SHA1_HEXSIZE;
inline constexpr auto GIT_OID_SHA1_HEXZERO = mwrap_libgit2_capture::value_GIT_OID_SHA1_HEXZERO;
inline constexpr auto GIT_OID_SHA1_SIZE = mwrap_libgit2_capture::value_GIT_OID_SHA1_SIZE;
inline constexpr auto GIT_OID_SHA1_ZERO = mwrap_libgit2_capture::value_GIT_OID_SHA1_ZERO;
inline constexpr auto GIT_PATH_LIST_SEPARATOR = mwrap_libgit2_capture::value_GIT_PATH_LIST_SEPARATOR;
inline constexpr auto GIT_PATH_MAX = mwrap_libgit2_capture::value_GIT_PATH_MAX;
inline constexpr auto GIT_PROXY_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_PROXY_OPTIONS_INIT;
inline constexpr auto GIT_PROXY_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_PROXY_OPTIONS_VERSION;
inline constexpr auto GIT_PUSH_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_PUSH_OPTIONS_INIT;
inline constexpr auto GIT_PUSH_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_PUSH_OPTIONS_VERSION;
inline constexpr auto GIT_REBASE_NO_OPERATION = mwrap_libgit2_capture::value_GIT_REBASE_NO_OPERATION;
inline constexpr auto GIT_REBASE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_REBASE_OPTIONS_INIT;
inline constexpr auto GIT_REBASE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_REBASE_OPTIONS_VERSION;
inline constexpr auto GIT_REFDB_BACKEND_INIT = mwrap_libgit2_capture::value_GIT_REFDB_BACKEND_INIT;
inline constexpr auto GIT_REFDB_BACKEND_VERSION = mwrap_libgit2_capture::value_GIT_REFDB_BACKEND_VERSION;
inline constexpr auto GIT_REF_FORMAT_ALLOW_ONELEVEL = mwrap_libgit2_capture::value_GIT_REF_FORMAT_ALLOW_ONELEVEL;
inline constexpr auto GIT_REF_FORMAT_NORMAL = mwrap_libgit2_capture::value_GIT_REF_FORMAT_NORMAL;
inline constexpr auto GIT_REF_FORMAT_REFSPEC_PATTERN = mwrap_libgit2_capture::value_GIT_REF_FORMAT_REFSPEC_PATTERN;
inline constexpr auto GIT_REF_FORMAT_REFSPEC_SHORTHAND = mwrap_libgit2_capture::value_GIT_REF_FORMAT_REFSPEC_SHORTHAND;
inline constexpr auto GIT_REF_INVALID = mwrap_libgit2_capture::value_GIT_REF_INVALID;
inline constexpr auto GIT_REF_LISTALL = mwrap_libgit2_capture::value_GIT_REF_LISTALL;
inline constexpr auto GIT_REF_OID = mwrap_libgit2_capture::value_GIT_REF_OID;
inline constexpr auto GIT_REF_SYMBOLIC = mwrap_libgit2_capture::value_GIT_REF_SYMBOLIC;
inline constexpr auto GIT_REMOTE_CALLBACKS_INIT = mwrap_libgit2_capture::value_GIT_REMOTE_CALLBACKS_INIT;
inline constexpr auto GIT_REMOTE_CALLBACKS_VERSION = mwrap_libgit2_capture::value_GIT_REMOTE_CALLBACKS_VERSION;
inline constexpr auto GIT_REMOTE_CONNECT_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_REMOTE_CONNECT_OPTIONS_INIT;
inline constexpr auto GIT_REMOTE_CONNECT_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_REMOTE_CONNECT_OPTIONS_VERSION;
inline constexpr auto GIT_REMOTE_CREATE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_REMOTE_CREATE_OPTIONS_INIT;
inline constexpr auto GIT_REMOTE_CREATE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_REMOTE_CREATE_OPTIONS_VERSION;
inline constexpr auto GIT_REPOSITORY_INIT_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_REPOSITORY_INIT_OPTIONS_INIT;
inline constexpr auto GIT_REPOSITORY_INIT_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_REPOSITORY_INIT_OPTIONS_VERSION;
inline constexpr auto GIT_REVERT_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_REVERT_OPTIONS_INIT;
inline constexpr auto GIT_REVERT_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_REVERT_OPTIONS_VERSION;
inline constexpr auto GIT_REVPARSE_MERGE_BASE = mwrap_libgit2_capture::value_GIT_REVPARSE_MERGE_BASE;
inline constexpr auto GIT_REVPARSE_RANGE = mwrap_libgit2_capture::value_GIT_REVPARSE_RANGE;
inline constexpr auto GIT_REVPARSE_SINGLE = mwrap_libgit2_capture::value_GIT_REVPARSE_SINGLE;
inline constexpr auto GIT_STASH_APPLY_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_STASH_APPLY_OPTIONS_INIT;
inline constexpr auto GIT_STASH_APPLY_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_STASH_APPLY_OPTIONS_VERSION;
inline constexpr auto GIT_STASH_SAVE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_STASH_SAVE_OPTIONS_INIT;
inline constexpr auto GIT_STASH_SAVE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_STASH_SAVE_OPTIONS_VERSION;
inline constexpr auto GIT_STATUS_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_STATUS_OPTIONS_INIT;
inline constexpr auto GIT_STATUS_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_STATUS_OPTIONS_VERSION;
inline constexpr auto GIT_STATUS_OPT_DEFAULTS = mwrap_libgit2_capture::value_GIT_STATUS_OPT_DEFAULTS;
inline constexpr auto GIT_STREAM_VERSION = mwrap_libgit2_capture::value_GIT_STREAM_VERSION;
inline constexpr auto GIT_SUBMODULE_STATUS__INDEX_FLAGS = mwrap_libgit2_capture::value_GIT_SUBMODULE_STATUS__INDEX_FLAGS;
inline constexpr auto GIT_SUBMODULE_STATUS__IN_FLAGS = mwrap_libgit2_capture::value_GIT_SUBMODULE_STATUS__IN_FLAGS;
inline constexpr auto GIT_SUBMODULE_STATUS__WD_FLAGS = mwrap_libgit2_capture::value_GIT_SUBMODULE_STATUS__WD_FLAGS;
inline constexpr auto GIT_SUBMODULE_UPDATE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_SUBMODULE_UPDATE_OPTIONS_INIT;
inline constexpr auto GIT_SUBMODULE_UPDATE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_SUBMODULE_UPDATE_OPTIONS_VERSION;
inline constexpr auto GIT_TRANSPORT_INIT = mwrap_libgit2_capture::value_GIT_TRANSPORT_INIT;
inline constexpr auto GIT_TRANSPORT_VERSION = mwrap_libgit2_capture::value_GIT_TRANSPORT_VERSION;
inline constexpr auto GIT_WORKTREE_ADD_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_WORKTREE_ADD_OPTIONS_INIT;
inline constexpr auto GIT_WORKTREE_ADD_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_WORKTREE_ADD_OPTIONS_VERSION;
inline constexpr auto GIT_WORKTREE_PRUNE_OPTIONS_INIT = mwrap_libgit2_capture::value_GIT_WORKTREE_PRUNE_OPTIONS_INIT;
inline constexpr auto GIT_WORKTREE_PRUNE_OPTIONS_VERSION = mwrap_libgit2_capture::value_GIT_WORKTREE_PRUNE_OPTIONS_VERSION;
inline constexpr auto LIBGIT2_SOVERSION = mwrap_libgit2_capture::value_LIBGIT2_SOVERSION;
inline constexpr auto LIBGIT2_VERSION = mwrap_libgit2_capture::value_LIBGIT2_VERSION;
inline constexpr auto LIBGIT2_VERSION_MAJOR = mwrap_libgit2_capture::value_LIBGIT2_VERSION_MAJOR;
inline constexpr auto LIBGIT2_VERSION_MINOR = mwrap_libgit2_capture::value_LIBGIT2_VERSION_MINOR;
inline constexpr auto LIBGIT2_VERSION_NUMBER = mwrap_libgit2_capture::value_LIBGIT2_VERSION_NUMBER;
inline constexpr auto LIBGIT2_VERSION_PATCH = mwrap_libgit2_capture::value_LIBGIT2_VERSION_PATCH;
inline constexpr auto LIBGIT2_VERSION_PRERELEASE = mwrap_libgit2_capture::value_LIBGIT2_VERSION_PRERELEASE;
inline constexpr auto LIBGIT2_VERSION_REVISION = mwrap_libgit2_capture::value_LIBGIT2_VERSION_REVISION;
inline constexpr auto LIBGIT2_VER_MAJOR = mwrap_libgit2_capture::value_LIBGIT2_VER_MAJOR;
inline constexpr auto LIBGIT2_VER_MINOR = mwrap_libgit2_capture::value_LIBGIT2_VER_MINOR;
inline constexpr auto LIBGIT2_VER_PATCH = mwrap_libgit2_capture::value_LIBGIT2_VER_PATCH;
inline constexpr auto LIBGIT2_VER_PRERELEASE = mwrap_libgit2_capture::value_LIBGIT2_VER_PRERELEASE;
inline constexpr auto LIBGIT2_VER_REVISION = mwrap_libgit2_capture::value_LIBGIT2_VER_REVISION;
using git_credtype_t = mwrap_libgit2_capture::type_git_credtype_t;
using git_otype = mwrap_libgit2_capture::type_git_otype;
using git_ref_t = mwrap_libgit2_capture::type_git_ref_t;
using git_reference_normalize_t = mwrap_libgit2_capture::type_git_reference_normalize_t;
using git_remote_completion_type = mwrap_libgit2_capture::type_git_remote_completion_type;

// The macros that compute, as functions: each argument is evaluated once.

inline bool GIT_ATTR_IS_TRUE(const char* attr) { return ::git_attr_value(attr) == ::GIT_ATTR_VALUE_TRUE; }
inline bool GIT_ATTR_IS_FALSE(const char* attr) { return ::git_attr_value(attr) == ::GIT_ATTR_VALUE_FALSE; }
inline bool GIT_ATTR_IS_UNSPECIFIED(const char* attr) { return ::git_attr_value(attr) == ::GIT_ATTR_VALUE_UNSPECIFIED; }
inline bool GIT_ATTR_HAS_VALUE(const char* attr) { return ::git_attr_value(attr) == ::GIT_ATTR_VALUE_STRING; }
inline bool GIT_ATTR_TRUE(const char* attr) { return GIT_ATTR_IS_TRUE(attr); }                  // deprecated upstream
inline bool GIT_ATTR_FALSE(const char* attr) { return GIT_ATTR_IS_FALSE(attr); }                // deprecated upstream
inline bool GIT_ATTR_UNSPECIFIED(const char* attr) { return GIT_ATTR_IS_UNSPECIFIED(attr); }    // deprecated upstream

// Upstream's initializer casts the constness away, and so does this: the buffer is read, never freed or grown.
inline ::git_buf GIT_BUF_INIT_CONST(const char* text, ::size_t length) { return {const_cast<char*>(text), 0, length}; }

constexpr int GIT_INDEX_ENTRY_STAGE(const ::git_index_entry* entry) {
    return (entry->flags & GIT_INDEX_ENTRY_STAGEMASK) >> GIT_INDEX_ENTRY_STAGESHIFT;
}
constexpr void GIT_INDEX_ENTRY_STAGE_SET(::git_index_entry* entry, int stage) {
    entry->flags = static_cast<::uint16_t>((entry->flags & ~GIT_INDEX_ENTRY_STAGEMASK) | ((stage & 0x03) << GIT_INDEX_ENTRY_STAGESHIFT));
}
constexpr int GIT_IDXENTRY_STAGE(const ::git_index_entry* entry) { return GIT_INDEX_ENTRY_STAGE(entry); }              // deprecated upstream
constexpr void GIT_IDXENTRY_STAGE_SET(::git_index_entry* entry, int stage) { GIT_INDEX_ENTRY_STAGE_SET(entry, stage); }  // deprecated upstream

constexpr bool GIT_SUBMODULE_STATUS_IS_UNMODIFIED(unsigned int status) { return (status & ~GIT_SUBMODULE_STATUS__IN_FLAGS) == 0; }
constexpr bool GIT_SUBMODULE_STATUS_IS_INDEX_UNMODIFIED(unsigned int status) { return (status & GIT_SUBMODULE_STATUS__INDEX_FLAGS) == 0; }
constexpr bool GIT_SUBMODULE_STATUS_IS_WD_UNMODIFIED(unsigned int status) {
    return (status & (GIT_SUBMODULE_STATUS__WD_FLAGS & ~static_cast<unsigned int>(::GIT_SUBMODULE_STATUS_WD_UNINITIALIZED))) == 0;
}
constexpr bool GIT_SUBMODULE_STATUS_IS_WD_DIRTY(unsigned int status) {
    return (status & (static_cast<unsigned int>(::GIT_SUBMODULE_STATUS_WD_INDEX_MODIFIED) | ::GIT_SUBMODULE_STATUS_WD_WD_MODIFIED |
                      ::GIT_SUBMODULE_STATUS_WD_UNTRACKED)) != 0;
}

constexpr bool LIBGIT2_VERSION_CHECK(int major, int minor, int revision) {
    return LIBGIT2_VERSION_NUMBER >= major * 1000000 + minor * 10000 + revision * 100;
}
}  // namespace mcpplibs::mwrap::libgit2::macros

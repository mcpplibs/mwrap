// mcpplibs.mwrap.wslay — wslay (WebSocket frames and events, RFC 6455), as a C++ module. Every exported name is the
// upstream global of <wslay/wslay.h>, unchanged; the macros are in the .macros module, re-exported here.
module;
#include <wslay/wslay.h>
#include <wslay/wslayver.h>

export module mcpplibs.mwrap.wslay;

export import mcpplibs.mwrap.wslay.macros;

// types
export using ::wslay_error;
export using ::wslay_event_callbacks;
export using ::wslay_event_context;
export using ::wslay_event_context_ptr;
export using ::wslay_event_fragmented_msg;
export using ::wslay_event_fragmented_msg_callback;
export using ::wslay_event_genmask_callback;
export using ::wslay_event_msg;
export using ::wslay_event_msg_source;
export using ::wslay_event_on_frame_recv_chunk_arg;
export using ::wslay_event_on_frame_recv_chunk_callback;
export using ::wslay_event_on_frame_recv_end_callback;
export using ::wslay_event_on_frame_recv_start_arg;
export using ::wslay_event_on_frame_recv_start_callback;
export using ::wslay_event_on_msg_recv_arg;
export using ::wslay_event_on_msg_recv_callback;
export using ::wslay_event_recv_callback;
export using ::wslay_event_send_callback;
export using ::wslay_frame_callbacks;
export using ::wslay_frame_context;
export using ::wslay_frame_context_ptr;
export using ::wslay_frame_genmask_callback;
export using ::wslay_frame_iocb;
export using ::wslay_frame_recv_callback;
export using ::wslay_frame_send_callback;
export using ::wslay_io_flags;
export using ::wslay_opcode;
export using ::wslay_status_code;

// enumerators
export using ::WSLAY_BINARY_FRAME;
export using ::WSLAY_CODE_ABNORMAL_CLOSURE;
export using ::WSLAY_CODE_GOING_AWAY;
export using ::WSLAY_CODE_INTERNAL_SERVER_ERROR;
export using ::WSLAY_CODE_INVALID_FRAME_PAYLOAD_DATA;
export using ::WSLAY_CODE_MANDATORY_EXT;
export using ::WSLAY_CODE_MESSAGE_TOO_BIG;
export using ::WSLAY_CODE_NORMAL_CLOSURE;
export using ::WSLAY_CODE_NO_STATUS_RCVD;
export using ::WSLAY_CODE_POLICY_VIOLATION;
export using ::WSLAY_CODE_PROTOCOL_ERROR;
export using ::WSLAY_CODE_TLS_HANDSHAKE;
export using ::WSLAY_CODE_UNSUPPORTED_DATA;
export using ::WSLAY_CONNECTION_CLOSE;
export using ::WSLAY_CONTINUATION_FRAME;
export using ::WSLAY_ERR_CALLBACK_FAILURE;
export using ::WSLAY_ERR_INVALID_ARGUMENT;
export using ::WSLAY_ERR_INVALID_CALLBACK;
export using ::WSLAY_ERR_NOMEM;
export using ::WSLAY_ERR_NO_MORE_MSG;
export using ::WSLAY_ERR_PROTO;
export using ::WSLAY_ERR_WANT_READ;
export using ::WSLAY_ERR_WANT_WRITE;
export using ::WSLAY_ERR_WOULDBLOCK;
export using ::WSLAY_MSG_MORE;
export using ::WSLAY_PING;
export using ::WSLAY_PONG;
export using ::WSLAY_TEXT_FRAME;

// functions
export using ::wslay_event_config_set_allowed_rsv_bits;
export using ::wslay_event_config_set_callbacks;
export using ::wslay_event_config_set_max_recv_msg_length;
export using ::wslay_event_config_set_no_buffering;
export using ::wslay_event_context_client_init;
export using ::wslay_event_context_free;
export using ::wslay_event_context_server_init;
export using ::wslay_event_get_close_received;
export using ::wslay_event_get_close_sent;
export using ::wslay_event_get_queued_msg_count;
export using ::wslay_event_get_queued_msg_length;
export using ::wslay_event_get_read_enabled;
export using ::wslay_event_get_status_code_received;
export using ::wslay_event_get_status_code_sent;
export using ::wslay_event_get_write_enabled;
export using ::wslay_event_queue_close;
export using ::wslay_event_queue_fragmented_msg;
export using ::wslay_event_queue_fragmented_msg_ex;
export using ::wslay_event_queue_msg;
export using ::wslay_event_queue_msg_ex;
export using ::wslay_event_recv;
export using ::wslay_event_send;
export using ::wslay_event_set_error;
export using ::wslay_event_shutdown_read;
export using ::wslay_event_shutdown_write;
export using ::wslay_event_want_read;
export using ::wslay_event_want_write;
export using ::wslay_frame_context_free;
export using ::wslay_frame_context_init;
export using ::wslay_frame_recv;
export using ::wslay_frame_send;

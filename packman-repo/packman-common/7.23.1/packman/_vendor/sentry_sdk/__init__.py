from packman._vendor.sentry_sdk.hub import Hub, init
from packman._vendor.sentry_sdk.scope import Scope
from packman._vendor.sentry_sdk.transport import Transport, HttpTransport
from packman._vendor.sentry_sdk.client import Client

from packman._vendor.sentry_sdk.api import *  # noqa

from packman._vendor.sentry_sdk.consts import VERSION  # noqa

from packman._vendor.sentry_sdk.crons import monitor  # noqa
from packman._vendor.sentry_sdk.tracing import trace  # noqa

__all__ = [  # noqa
    "Hub",
    "Scope",
    "Client",
    "Transport",
    "HttpTransport",
    "init",
    "integrations",
    # From sentry_sdk.api
    "capture_event",
    "capture_message",
    "capture_exception",
    "add_breadcrumb",
    "configure_scope",
    "push_scope",
    "flush",
    "last_event_id",
    "start_span",
    "start_transaction",
    "set_tag",
    "set_context",
    "set_extra",
    "set_user",
    "set_level",
    "set_measurement",
    "get_current_span",
    "get_traceparent",
    "get_baggage",
    "continue_trace",
    "trace",
]

# Initialize the debug support after everything is loaded
from packman._vendor.sentry_sdk.debug import init_debug_support

init_debug_support()
del init_debug_support

from __future__ import absolute_import

from packman._vendor.sentry_sdk.hub import Hub
from packman._vendor.sentry_sdk.integrations import Integration
from packman._vendor.sentry_sdk.scope import add_global_event_processor
from packman._vendor.sentry_sdk.utils import _get_installed_modules

from packman._vendor.sentry_sdk._types import TYPE_CHECKING

if TYPE_CHECKING:
    from typing import Any
    from typing import Dict

    from packman._vendor.sentry_sdk._types import Event


class ModulesIntegration(Integration):
    identifier = "modules"

    @staticmethod
    def setup_once():
        # type: () -> None
        @add_global_event_processor
        def processor(event, hint):
            # type: (Event, Any) -> Dict[str, Any]
            if event.get("type") == "transaction":
                return event

            if Hub.current.get_integration(ModulesIntegration) is None:
                return event

            event["modules"] = _get_installed_modules()
            return event

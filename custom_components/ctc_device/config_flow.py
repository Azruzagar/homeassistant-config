"""Config flow for CTC GSi 12 virtual device."""
from homeassistant import config_entries
from homeassistant.core import callback
import voluptuous as vol

DOMAIN = "ctc_device"


class CTCDeviceConfigFlow(config_entries.ConfigFlow, domain=DOMAIN):
    """Single-step config flow — no user input needed."""

    VERSION = 1

    async def async_step_user(self, user_input=None):
        # Prevent duplicate entries
        await self.async_set_unique_id(DOMAIN)
        self._abort_if_unique_id_configured()

        if user_input is not None:
            return self.async_create_entry(title="CTC GSi 12", data={})

        return self.async_show_form(
            step_id="user",
            data_schema=vol.Schema({}),
            description_placeholders={},
        )
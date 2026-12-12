# Home Assistant config (shared parts)

Parts of my Home Assistant setup that may be useful to others. This is a curated copy of a
private config, so some entity names refer to devices you won't have. Comments are partly in
Swedish.

| Path | What it is |
|---|---|
| `packages/ctc/` | CTC GSi 12 heat pump over Modbus TCP: control, alarms, energy, overview, a watch on SpotNav's curve steering |
| `packages/lk_ics*.yaml` | LK ICS.2 underfloor heating (CU8 + wireless room units) via a Modbus TCP→RTU bridge |
| `packages/sigen_savings.yaml`, `dashboards/` | Sigenergy solar + battery: savings model with rolling battery cost, and its dashboard |
| `packages/energy_losses.yaml`, `packages/sauna_radiator.yaml` | Conversion-loss accounting, and an estimate of an unmetered radiator from phase power |
| `templates/` | Nord Pool price templates, pool and power sensors |
| `esphome/` | ESP32 Modbus bridges (CTC, LK ICS), P1 meter reader, SDM630 meter |
| `custom_components/ctc_device/` | Small integration that groups the CTC entities into one device |

## Using it
- Packages need `homeassistant: packages: !include_dir_named packages` (see `configuration.yaml`).
- IP addresses are examples (`192.168.1.x`); change them to your own.
- ESPHome configs read credentials from `esphome/secrets.yaml`; start from `esphome/secrets.yaml.example`.
- Notifications go to `notify.mobile_app_your_phone`; point them at your own device.

Third-party code in `esphome/my_components/p1reader` (Pär Svanström) and `esphome/sdm` (Reaper7)
is included under its own MIT licence, see the file headers.

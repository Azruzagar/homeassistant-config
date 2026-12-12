# Sparande-dashboard (Sigenergy)

Källa: `sigen_savings.yaml`. Sensorerna kommer från `packages/sigen_savings.yaml`.

## Installera
1. Dra in ändringarna i HA och **starta om** Home Assistant (nytt paket med `input_number`).
   Kontrollera först under Developer Tools -> YAML -> Check configuration.
2. Vänta ett par minuter så sensorerna får värden (de räknar från 0 från och med nu).
3. Skapa dashboarden, antingen
   - Inställningar -> Dashboards -> Lägg till -> "Sparande" (url `dashboard-sparande`), öppna den,
     ⋮ -> Redigera -> ⋮ -> Raw-konfigurationseditor och klistra in `sigen_savings.yaml`, eller
   - från terminalen (efter `python3 -I dashboards/build.py`):
     ```
     python3 -I tools/hews.py '{"type":"lovelace/dashboards/create","url_path":"dashboard-sparande","title":"Sparande","icon":"mdi:piggy-bank","show_in_sidebar":true,"require_admin":false,"mode":"storage"}'
     python3 -I tools/hews.py @dashboards/sigen_savings.json
     ```

## Justera
- `input_number.sigen_savings_seed_cost`: batteriets antagna snittkostnad (SEK/kWh) vid allra första
  start. Efter en eller två laddcykler har modellen rättat sig själv.
- Priser: import = `sensor.elpris_inkl_allt`, export = `sensor.elpris_inkl_natnytta`. Byt i
  `packages/sigen_savings.yaml` (variablerna `p_imp` / `p_exp`) om du vill räkna exporten annorlunda,
  t.ex. med `sensor.elpris_salj_ink_60_oring`.

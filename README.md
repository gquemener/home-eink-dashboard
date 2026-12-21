# Tableau maison

An ESPHome dashboard for the [Seeed reTerminal E1002](https://wiki.seeedstudio.com/reterminal_e10xx_main_page/), a 7.3" Spectra 6 color e-paper panel driven by an ESP32-S3.

![The dashboard, as drawn by the desktop simulator](docs/screenshot.png)

It shows:

- **Tempo**: today's EDF Tempo color as a 24-hour dial (peak hours solid, off-peak dotted), tomorrow's color, and the red days left in the season.
- **Electricity**: Linky consumption for the last 7 days, colored by each day's Tempo color, with the average and the change from the same week last year.
- **Bins**: the next collection of each bin, from the local collection calendar.
- **Water restrictions**: the current VigiEau restriction level for the commune.
- **Status**: Wi-Fi signal and battery level.

The device wakes up at 07:00, 11:30 (tomorrow's Tempo color is out) and 19:00 (time to put the bins out), refreshes the screen, then deep-sleeps until the next slot.

## Data sources

| Data | Source |
| --- | --- |
| Linky consumption | [conso.boris.sh](https://conso.boris.sh) (needs the Enedis consent and a token) |
| Tempo colors | [api-couleur-tempo.fr](https://www.api-couleur-tempo.fr) |
| Water restrictions | [VigiEau](https://vigieau.gouv.fr) API |
| Bin collections | Hard-coded in `trash_schedule.h` |

## Files

| File | Role |
| --- | --- |
| `tableau-maison.yaml` | The device: ESP32-S3, PSRAM, e-paper, battery, deep sleep. |
| `simulator.yaml` | The same dashboard in an 800×480 SDL window on the desktop. |
| `dashboard-common.yaml` | Shared by both: data fetching, fonts and the screen layout. |
| `dashboard.h` | Helpers: color inks, French dates, refresh schedule. |
| `trash_schedule.h` | The bin collection calendar. Update it when the year's calendar comes out. |
| `secrets.yaml.example` | Template for `secrets.yaml`. |

## Setup

```sh
cp secrets.yaml.example secrets.yaml   # then fill in Wi-Fi, Linky and VigiEau settings
```

### Simulator

Fetches the same real data as the device and draws it in a window (Linux, needs SDL2):

```sh
uvx --from esphome==2026.11.3 esphome run simulator.yaml
```

Each refresh also saves a BMP under `.esphome/snapshots/tableau-maison-sim/`. To preview another day and time:

```sh
faketime '2026-12-22 19:00:00' .esphome/build/tableau-maison-sim/.pioenvs/tableau-maison-sim/program
```

### Device

Connect the reTerminal over USB-C, then:

```sh
uvx --from esphome==2026.11.3 esphome run tableau-maison.yaml
```

Later updates can go over the air, but the device spends most of its time in deep sleep: flash just after a refresh, or over USB.

## License

[MIT](LICENSE)

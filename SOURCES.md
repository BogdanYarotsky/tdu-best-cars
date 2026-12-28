# Sources

## The records

- Leaderboards: [speedrun.com/test_drive_unlimited](https://www.speedrun.com/test_drive_unlimited). For scripts: `https://www.speedrun.com/api/v1/runs?game=j1n3gwdp&max=200&offset=0`, no key needed. Read on 26 December 2026: 689 runs.
- Each record's run and video: `data/events.csv`, and "Check it" on the [records page](https://bogdanyarotsky.github.io/tdu-best-cars/records.html). A race time in a note, such as 0:57, opens the video there.
- speedrun.com doesn't ask which car a run uses. It is known for 245 runs, 233 with cars and 12 with bikes: from what the video shows or the runner's own text under it (about 100 runs).
- Speeds were read off the speedometer in 72 videos, one reading every one or two seconds, taken from still pictures by AI agents: good to 1 to 3 km/h (`data/speeds.csv`). `video_second` counts from the start of the video; `data/run-starts.csv` has the second at which the race clock starts, good to about 1 s.

## How the cars drive

Learned from [OpenTestDriveUnlimited](https://github.com/opentestdriveunlimited/OpenTestDriveUnlimited), a rebuilt source of the PC version, as it stood on 23 December 2026 (commit 83e7f98). To check a claim there, in `source/physics/vehicle/vehicle_simulation.cpp`: tyre forces from line 268, engine from 479, differentials from 539, driving aids from 1578. None of that code is in this repo.

The Xbox's own code wasn't read.

## The cars, roads and events

From the game itself, so you need your own copy; its files are copyrighted and not handed out here. On the disc:

| What | File |
|---|---|
| cars, kits, prices | `Database/DB.bnk.zc`, `DB_US.bnk.zc` |
| the island's roads | `Hawai_ROAD_MAP.IA`, `Hawai_ROAD_DETAIL.IA` |
| events | `EuroZ/Bnk/IGE` |
| the developers' turning speeds | `EuroZ/Bnk/Database`, `AIConfig.xml` |
| torque curves | `.btrq` in each car's archive |

## Players' tests and guides

- 63 laps of one track, one player (Falco_du_Gento), Xbox 360, 2007: a post called "Test Drive Unlimited - Classement sur circuit" (`falco-du-gento.skyrock.com/993841904-Test-Drive-Unlimited-Classement-sur-circuit.html`). The blog is gone. Its [front page of 2013](https://web.archive.org/web/20130818020136/http://falco-du-gento.skyrock.com/) in the Web Archive names the post; the post itself isn't there. The times come from 38 search excerpts, so single laps may be misread.
- [The best car of each class](https://gamefaqs.gamespot.com/boards/928101-test-drive-unlimited/44126696), a forum thread of 2008.
- What players wrote about class B: links in [WHY.md](WHY.md).

# Test Drive Unlimited: the best car for every event

**245 speedruns checked for their car, 72 of the videos read second by second: 5,223 speedometer readings. 145 cars, 10 bikes, 120 events.**

The best car for each event isn't an opinion here. It is derived mathematically from the game's own physics formulas: tyre grip, engine, gearbox, drag, suspension and driving aids, for every car and kit on the game's own roads. The result is checked against the speedrun records. For the 2006 game with all its DLC.

**Open the pages** (made for a phone):

- [The best car for each of the 120 events](https://bogdanyarotsky.github.io/tdu-best-cars/event-cars.html)
- [Every car, quickest first](https://bogdanyarotsky.github.io/tdu-best-cars/ranking.html), by class, for twisty or fast roads, stock or with a kit
- [Every record beside the simulated time](https://bogdanyarotsky.github.io/tdu-best-cars/records.html), with links to the run and the video

## The quickest car of each class

Average over the 84 races and time trials, each car with its best kit. Under 2% is a tie.

| Class | First | Next |
| --- | --- | --- |
| A | Saleen S7 Twin-Turbo, kit 3 | Koenigsegg CCR +3.2% |
| B | Farboud Supercharged GTS Prototype 2005*, kit 3 | Dodge Viper SRT 10 +0.7%, RUF Rturbo +1.3%, Dodge Viper SRT-10 Coupe +1.5%: a tie |
| C | TVR T440R, kit 3 | TVR Sagaris +2.6% |
| D | RUF RGT, kit 3 | RUF RK Spyder +0.4%, Lamborghini Countach 25th Anniversary +1.5%, Aston Martin V8 Vantage +1.6%: a tie |
| E | NISSAN Skyline GTR R34, kit 3 | Pontiac GTO +2.3% |
| F | Lexus LS 600h L, kit 3 | Alfa Romeo GT 300 hp +2.9% |
| G | Shelby Cobra Daytona Coupe, kit 3 | Lamborghini Miura P400SV +5.7% |

\* No known run used it. The proven car of class B is the RUF Rturbo, which holds 7 of the class's 13 records: [WHY.md](WHY.md).

## How good is it?

- It names the record car in **92 of 108** car events: 20 of 21 of the events for any car, 49 of 54 of those for classes A and C to G, 18 of 20 of those for one brand, but only **5 of 13 in class B**, where the cars are closest. Where it misses, the record car is at most 2.0% behind the simulation's first.
- To be fair: naming one car per class after seeing the records does as well, and one runner holds 82 of the 108.
- Half of the 84 race and time trial records are within 2.8% of the simulated time.
- Where runners agree with each other, the simulation is nearer to them. With three people or more and the second within 1% of the first, record and simulation are 1.5% apart in the middle. On little explored roads, 3.3%.
- The formulas come from the rebuilt source of the PC version. 18 numbers couldn't be read from the files and had to be set, from figures the game shows, the runs' speedometers and the times of three sprint records ([METHOD.md](METHOD.md)). None was fitted to who holds a record. But it was built while looking at them, so the honest test is any clean run set after 26 December 2026.
- The 12 bike events have a simpler simulation. It names the record bike in 8 of 12.

## Where time may be left

Records well behind the simulation, on roads without traffic, police or penalties that aren't well explored:

| Event | Record | Simulated | Record slower by | Computer cars ahead | People |
| --- | --- | --- | --- | --- | --- |
| [Tackling the giant hairpins](https://www.speedrun.com/test_drive_unlimited/runs/zgjv93nz) | 2:39.84 | 2:31.47, Saleen S7 Twin-Turbo | 8.4 s (5.5%) | none | 3 |
| [Return to sender](https://www.speedrun.com/test_drive_unlimited/runs/y8n1rl5y) | 4:01.93 | 3:49.80, Saleen S7 Twin-Turbo | 12.1 s (5.3%) | 5 | 2 |
| [Eliminator at your service](https://www.speedrun.com/test_drive_unlimited/runs/zger7gdy) | 4:35.20 | 4:24.55, Saleen S7 Twin-Turbo | 10.6 s (4.0%) | 7 | 2 |
| [The Dream at your Fingertips](https://www.speedrun.com/test_drive_unlimited/runs/zppx4pnz) | 4:06.84 | 3:58.43, Saleen S7 Twin-Turbo | 8.4 s (3.5%) | 7 | 2 |
| [The Canyon's Revenge](https://www.speedrun.com/test_drive_unlimited/runs/y9kpporz) | 2:51.47 | 2:45.74, Saleen S7 Twin-Turbo | 5.7 s (3.5%) | 7 | 2 |
| [Mountain Peak Ride](https://www.speedrun.com/test_drive_unlimited/runs/y68xln1z) | 1:43.77 | 1:39.47, Saleen S7 Twin-Turbo | 4.3 s (4.3%) | 7 | 3 |
| [Aston Martin Day](https://www.speedrun.com/test_drive_unlimited/runs/zn2g2g7z) | 1:38.93 | 1:34.94, Aston Martin V8 Vantage | 4.0 s (4.2%) | 5 | 3 |

- **Tackling the giant hairpins** is the best bet: a time trial, so nobody is in the way, and its record was behind in every version of the simulation.
- **The others are races.** The computer cars at the start don't explain the gaps: by 500 m the middle race run on video has lost 0.2 s to the simulation, which starts alone, and the middle time trial 0.3 s. But most of these gaps appeared only with the simulation's latest driving line. The line fits the speeds in bends on video better than the one before, but it may be too good here.

## What it can't do

- **It is a very good driver on a clear road**, not a perfect one. It takes no short cuts, starts alone and meets no traffic or police. A record can beat it: 39 of the 84 do.
- **Lexus LS 600h L**: about 3% quicker in its runs than simulated. Not explained yet.
- **Narrow mountain roads**: three records are 10 to 13% slower than simulated.
- **Speed events**: less exact than the roads. Half of the 24 records are within 3.8% of the simulated time, but they run from 13% quicker to 18% slower.
- **How a car feels** isn't in the files. Two measures were tried and didn't agree with each other.

## PC or Xbox 360?

The car figures come from the Xbox 360 version with its DLC, the driving formulas from the PC version, and all records but one were set on PC. That fits together: the PC game's own database (version 1.66A with the Megapack) has the same driving figures for all 148 vehicles both versions share, and for all their kits.

Seven vehicles were never released on PC, and the pages mark them "Xbox 360 only": Audi A4 Touring Car, Lamborghini Diablo GT, Cadillac Sixteen, Nissan 350Z Roadster 2004, Pontiac Solstice, Ferrari Dino 246 GTS and Triumph Daytona 995i.

## Check it, or build on it

- [METHOD.md](METHOD.md): how it works, how it was tested, what was tried and dropped
- [WHY.md](WHY.md): why the winners win, and cars worth a try
- [SOURCES.md](SOURCES.md): where every figure comes from
- [AGENTS.md](AGENTS.md): start here if you are an AI agent, or point yours at it
- `data/`: all results as CSV, and 5,223 speedometer readings from 72 record videos
- `code/`: the lap and the driving line

**Not in here**: the game's files or code, the rebuilt source, the roads, tyre data, torque curves and hidden driving figures, but for the few that [WHY.md](WHY.md) quotes to explain a result. `data/cars.csv` holds only what the game shows in its shops. You need your own copy of the game to run the whole simulation; [AGENTS.md](AGENTS.md) says how.

Found a mistake, or a run that proves it wrong? Open an issue with a link to the video.

## Credits

- The runners of [speedrun.com/test_drive_unlimited](https://www.speedrun.com/test_drive_unlimited), whose runs are the test
- [OpenTestDriveUnlimited](https://github.com/opentestdriveunlimited/OpenTestDriveUnlimited), the rebuilt source of the PC version, which shows how the cars really drive
- Falco_du_Gento, who timed 63 cars on one track in 2007
- Built with AI agents (Claude, reviewed by Gemini)

## Licences and names

- The code in `code/` and the scripts inside the pages: [MIT](code/LICENSE).
- The texts, the pages and the simulated results: [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/).
- The record times and links are not covered by either. They come from [speedrun.com](https://www.speedrun.com/test_drive_unlimited) and its runners under its [Leaderboard Data License](https://www.speedrun.com/pages/leaderboard-data-license), which rules out training AI models on them; runs of people who never accepted that licence stay under CC BY-NC 4.0.
- Not covered either, as they were not made here: the names, the figures the game's shops show and the lap times of 2007.
- Test Drive Unlimited and the names of the cars are trademarks of their owners, used only to say which game and which car is meant. This is a fan project without ads or income, not made, approved or sponsored by the makers of the game, the car makers or speedrun.com.

# For AI agents (and curious people)

This repo holds the results and the method of a lap-time simulation for *Test Drive Unlimited* (2006). It is generated: suggest changes to a text or a figure in an issue, with the evidence. Read `README.md` first, then `METHOD.md`.

## What is here

| File | What |
|---|---|
| `data/events.csv` | one row an event: who may enter, length, traffic, `computer_cars` a race starts behind, record with run and video link, how explored it is, known short cuts, the quickest simulated time, the three quickest cars. `record_car_place` counts only vehicles the PC version has, as all records but Ascent of the Confoulan are PC runs; for the bike events so does `best_simulated_s` |
| `data/times.csv` | simulated seconds of every car with every kit on the 108 car events; `low` and `high` over nine settings of the driver; `may_enter` = 1 if the event lets the car in. Empty seconds: it never holds the speed asked for; empty `high`: not at every setting |
| `data/bike-times.csv` | the ten bikes, at four settings |
| `data/ranking.csv` | every list of the ranking page: `list` tuned or stock, `roads` all, twisty, fast or enter (those the class can enter), `scope` All or a class; place with its range, gap in % |
| `data/cars.csv` | what the game's shops show: price, power, weight, 0-100, top speed, stopping distance, handling, for every vehicle and kit; `xbox_only` = never released on PC |
| `data/speeds.csv`, `data/run-starts.csv` | speedometer readings from the record videos |
| `data/race-starts.csv` | seconds 12 race and 9 time trial runs lose to the simulation by 25 m to 3 km, from standstill: what the computer cars at the start cost |
| `data/laps-2007.csv` | a player's laps of one track, the only test nobody fitted to |
| `code/lap.c` | the lap: tables of what a car can do, driven along a line; `score()` has the rules of the speed events |
| `code/line.c` | the best line inside the road for a given price of length and of bending (`line_qp2`); the search over prices is described in step 5 |
| `code/shape.py` | what counts as a twisty and a fast road |
| `docs/` | the pages; their data is inside the HTML as JSON |

`event_id` is the event's file name in the game and joins the tables.

## What is not here, and how to get it

The game's files and the rebuilt source belong to others, so neither is included: no roads, tyre data, torque curves or table of the hidden driving figures. With your own copy of the game (the byte order below is the Xbox 360's; PC files are little-endian):

1. From the game's files you need `TDU_CarPhysicsData` and the kits from the database, the torque curves (`.btrq`), `Physics/tires.bnk` (`tire2.bpjka` at 0x2000: 91 big-endian floats from byte 20: maximum load, 11 of the lengthwise curve, 15 of the sideways curve, 32 angles, 32 ratios), the road map `Hawai_ROAD_MAP.IA` and the event files (`IGE`).
2. You need a model of the car's tyres, engine, gearbox, brakes, springs and driving aids. `METHOD.md` describes the one used here, `SOURCES.md` names where it was learned.
3. Put a rigid body around it: mass, box inertia, four springs, drag 0.5 x density x width x (height - front ride height - 0.1 m) x `Cx_Length`. The constants are in `METHOD.md`.
4. For each car and kit find, at 26 speeds and up to 3.5 g sideways in steps of 0.1 g: the hardest pull and braking, the free acceleration in each gear, coasting, and the highest sideways acceleration. That is what `code/lap.c` reads (struct `Car`), together with the shift time, the top speed of each gear, the springs and dampers, the most the driven wheels can push, and the launch from rest to 14 m/s (seconds, metres, gear).
5. Trace each event's road from its checkpoints over the road map, find the line with `code/line.c` (call it a few times, each time from the line it gave; try 8 prices of length, each with and without the weight on the wheels, and keep for each bend what is quickest), and drive it with `laps()`.
6. Compare with `data/times.csv`. The order of the cars should match first; the times follow from the line.

## Rules that kept it honest

- The records are the test. Never tune the simulation to who holds one.
- A constant needs evidence of its own: the game's figures or a speedometer.
- Before explaining a gap, look for a short cut (`leaves_the_road`), traffic (`meets`), computer cars (`computer_cars`), and how explored the record is.
- Never rank by the dealer's bars. Of what the dealer shows, the driving code reads only power, weight and top speed.
- Gaps under 2% are ties. Say so.
- Two readings to be careful with: video `UDvv7LOw07c` is read only up to its first bend, and `kuzLwQpji-o` restarts at 1:08.

## Open questions

1. Why does the LS 600h L corner at about 2.0 g in tight bends, when the code gives 1.65?
2. Is the Farboud really the quickest of class B (`WHY.md`)? A filmed 0-200 from its free test drive would tell: the two answers are 0.6 s apart without a kit.
3. Which way does the Tour of the Island's record go? The game counts 190 km, the simulated way is 181.
4. New runs since 26 December 2026: does the simulation still name the car and come within 3% on well explored roads?
5. Which short cuts are still missing from `leaves_the_road`? Four runs are shorter than the simulated road without a known reason (`METHOD.md`, end of "Known to be off").
6. Is the latest driving line too good for the Saleen S7? Five of the six races in the README's table were level with the simulation before it.

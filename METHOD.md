# How the cars are ranked

Version of 28 December 2026. All figures marked as simulated are estimates.

## The simulation

It drives all 145 cars, stock and with each kit, over the real road of all 108 car events. The ten bikes have a simpler simulation of their own, apart from the cars.

1. **Roads.** The computer drivers' road map on the disc: 1,639 km with width, slope and banking. Where side roads are open, each car takes the quickest way found, not the shortest, and passes speed cameras in any order, as the game allows.
2. **Driving line.** The quickest one inside the road, 1 m from its edges, bend by bend. Bending costs its square, length costs a price; for each bend the price is taken, out of 16 tries, that gives seven cars, one a class, the least time together. The line turns where the wheels carry weight, not on a crest. (`code/line.c` finds the line for given prices.) The speed events keep the smoothest line instead.
3. **What a car can do.** The tyre, engine, gearbox, brake, spring and driving-aid model of [OpenTestDriveUnlimited](https://github.com/opentestdriveunlimited/OpenTestDriveUnlimited), under a simple rigid body. It gives, at 26 speeds from 18 to 454 km/h, how hard the car can pull, brake and corner, alone and together.
4. **The lap.** `code/lap.c` drives those tables along the line: a braking curve from the end backwards, then forward at full throttle until it meets the curve. Cars take off over crests on their own springs. In a "reach a speed" event the speed has to be held for a second, as in the game: it compares the goal with the lowest of the last 60 frames, and the records' rules ask for 60 frames a second.
5. **The ranking.** The average over the 84 races and time trials, each with the same weight, with the car's quickest kit. The speed events are left out.

## The constants

18 numbers couldn't be read from the game's files. Most are entries of its own `Physics.ini`, which is encrypted: the rebuilt source shows their names, not their values. The others are two corrections (driven front wheels, engine inertia) and the driver.

16 were set from the game's own figures (shown 0-100, kits, braking, top speeds, the developers' turning test), the wheelspin from the times of three sprint records, the gear change from speedometers. None from who holds a record.

| Constant | Value |
|---|---|
| tyre friction, rear wheels | 1.755 |
| the same for the front, against the rear | 1.12 |
| `ReactionScale`, which divides the push: rear; front against rear | 0.775; 0.739 |
| air density | 1.866 |
| shift time of the game's box, slow and quick (`UpshiftDelay`) | 0.765 s, 0.175 s |
| brakes (tyre friction included) | 1.165 |
| the automatic's `UpshiftBand`, `DownshiftBand` | 0.621, 0.322 |
| `EngineBrakePower`; `TorqueInertiaUp` | 0.52; 0.07 |
| engine inertia against the rebuilt source | half |
| height of the centre of gravity against the file | 1.0 |
| the driver's gear change | 0.10 s |
| grip in bends (tyre friction included) | 3.0 |
| sideways slip the driver allows | 0.10 |
| wheelspin the driver allows | 0.4 |

The code multiplies grip in bends and brakes by the tyre friction. So its own coefficients are 3.0 / 1.755 = 1.709 at the rear and 3.0 / (1.755 x 1.12) = 1.526 at the front, and for the front brakes 1.165 / 1.12 = 1.040.

The driver starts at full throttle in first and keeps the throttle down on straights, as read off the speedometer in 72 record videos (`data/speeds.csv`).

## What the car really has

| Property | From the game's database |
|---|---|
| Push | power / weight x the hidden drive factor (`coef_accel`, plus the kit's bonus). It multiplies grip under power too |
| Driven wheels | front wheels turn the same torque into 1.35 times the push of rear ones. That decides class E for the Skyline; the Lexus LS 600h L wins by its power first |
| Drag | width x (height - front ride height - 0.1 m) x `Cx_Length` |
| Grip in bends | `coef_grip` x balance, times 70% at 0.15 hp per kg rising to 100% at 0.30; any kit adds 5% |
| Top speed | as shown, plus the kit's percentage; a car can run up to 11% past it |

The database calls the RUF Rturbo 4WD but sends nothing to the front. The simulation takes it as it stands there; the lists call it rear-drive.

## Tests

**The records.** The record's car is named for all 108 car events: 104 read off the videos and the runners' own descriptions, 4 by the car's shape or the runner's other videos (The Last of the Legends, 170 mph in heavy traffic, Objective: Time, Return to sender).

| Method | All 108 |
|---|---|
| **The simulation** | **92 (85%)** |
| The same, only cars ever seen in a run | 98 (91%) |
| Best car per class or brand, named after seeing the answers | 97 (90%) |

- By kind of event: 20 of 21 of the events for any car (20 of these records are the Saleen S7's), 49 of 54 for classes A and C to G, 18 of 20 for one brand, 5 of 13 for class B. In class B it does better in the sprints than on the roads: of the nine races and time trials it names one.
- One name per class does as well, as runners use one car per class, and one runner holds 82 of the 108 records. What the simulation adds is how big the gaps are, why, and the order of the cars nobody races.
- Not blind: more than 18 settings were scored on these records while it was built. Other simulated drivers give 81 to 89%.
- 39 of the 84 road records are quicker than the simulation's best car. Half of the roads come out within 2.8% of the record.
- On the 41 roads without traffic, police or penalties the middle record is 1.1% quicker than the simulation, on the other 43 1.2% slower.
- Races start behind up to 7 computer cars, the simulation starts alone. That costs the middle run nothing: by 500 m 12 races on video are 0.2 s behind the simulation, 9 time trials 0.3 s (`data/race-starts.csv`). Only three of the races, all for one brand, lose over half a second: Alfa Romeo Day and Aston Martin Day 1 s, Pagani Day 2 s.
- Without traffic and short cuts the middle race record is 1.2% slower than simulated (22 races), the middle time trial 1.1% quicker (11).

**The 2007 laps.** Nobody fitted anything to these: Falco_du_Gento timed 63 cars on one track, alone, on the Xbox 360, 59 of them with kit 3 and four without a kit (`data/laps-2007.csv`). On 62 of them the simulation has the same order to 0.92 (rank correlation) and scatters by 2.3%; with an ordinary player's gear changes and driving aid 0.94 and 1.6%. Much of that is the classes standing apart: inside class A, C and G it is 0.8 to 0.9, inside B and D only 0.5 to 0.6. His blog is gone and the times come from search excerpts, so single ones may be misread.

**The game's own figures.** 107 of 145 stock cars reach the shown 0-100 within 3%. Grip in bends scatters by 3.3% against the developers' own turning speeds (109 cars). The constants were set on these figures, so this shows how well 18 numbers fit 145 cars, not an independent test.

**Bends on video.** In 49 bends the slowest speed on the speedometer is 0.98 of the simulated one in the middle.

**The PC game.** Its database (version 1.66A with the Megapack) has the same driving figures as the Xbox 360's for all 148 vehicles both have, and for all 107 kits.

## How explored is a record

Few people race each event, so not every record is near what is possible. The records page marks how far the runners have found the best way, by whether they agree with each other. The simulation has no part in it.

- **Well**: three people or more, the second within 1% of the first.
- **Partly**: three people or more, the second within 2.5%.
- **Little**: the rest.

On the 73 races and time trials without a known short cut (+ = the record is slower than the simulation):

| Explored | Roads | Middle | Half are within | Records over 5% slower |
| --- | --- | --- | --- | --- |
| Well | 24 | +0.3% | 1.5% | 2 |
| Partly | 17 | +1.2% | 2.3% | 4 |
| Little | 32 | +2.4% | 3.3% | 9 |

- So where runners agree, the simulation is nearer to their record. It isn't chance: rank correlation 0.36 between the second person's distance and the size of the difference, either way, 2 in 1,000 by luck. On the 33 roads without traffic or penalties it is weaker (0.29, 1 in 10 by luck).
- It does not show that little explored records are slow. The column "Middle" looks like it, but only since the simulation's latest driving line; in the version before it was -0.3, +0.7 and -0.2%.
- The limits 1% and 2.5% were set by eye, after seeing the data.
- Agreement isn't proof, as runners copy each other's car and line.

## How sure is a place

- A car's average is good to about 2%. The car in front is really the quicker one about 6 times in 10 at a gap of 1%, 8 in 10 at 2%, 9 in 10 at 4%.
- "Could be" on the pages is the widest range over nine settings of the driver and a 2% error of the car.

## Known to be off

- **Lexus LS 600h L**: about 3% quicker in its seven runs than simulated, most of it in tight bends (about 2.0 g on video, 1.65 simulated). On Halawai Boulevard it also reaches 254 km/h, simulated 239. Not explained.
- **Narrow mountain roads**: the record is 10 to 13% slower than simulated in Jackpot (contact is punished), Head to head is the only way (everyday traffic comes the other way) and Ascent of the Pacaut (both).
- **Shelby Daytona**: pulls 8 to 11% less from 50 to 150 km/h on video than simulated. It stays first in class G.
- **Tour of the Island**: the game counts 190 km, the simulation drives 181.
- **Speed events**: half of the 24 records are within 3.8% of the simulated time, but they run from 13% quicker to 18% slower. The shortest take 7 to 17 s, and a second of traffic weighs a lot there.
- **Short cuts not yet found**: in Return on Investment, Maserati Trophy, Tackling the giant hairpins and Lucky Day the record run is 3 to 7% shorter than the simulated road, by its speedometer.

## Tried and dropped

- Lines that use the verge: every road gets quicker by the same, the scatter no smaller.
- The smoothest line instead of the quickest: swings too wide where a road turns back on itself, 0.9 s lost per tight bend.
- The best throttle at every speed: too good a driver out of slow bends.
- Front wheels free to slip further: right for the LS 600h L, but 3 to 5% too quick for the S7 and the Z06.
- More slip in slow bends only: inside the noise, not worth a constant.
- Path finding across country, for short cuts: it would need every wall, tree and slope. Known short cuts can be measured from the video; they are in `data/events.csv`, column `leaves_the_road`.
- Correcting every car to its shown 0-100: predicts fewer records (81%).

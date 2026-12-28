# Why the winners win

From the simulation ([METHOD.md](METHOD.md)), version of 28 December 2026. "Drive factor" is a hidden number in the game's car database, 0.55 to 1.42 before the kit. It multiplies the car's push and its grip under power, and the dealer never shows it. Each "worth" is the winner's loss when it gets that one thing from its rival.

| Class | First | Ahead of second | What decides | Sure? |
|---|---|---|---|---|
| A | Saleen S7 | 3.2% (Koenigsegg CCR) | drive factor 1.40 against 1.06: worth 7.0%. The CCR wins the longest, fastest roads by its lower drag | yes, at every setting |
| B | Farboud GTS, in no known run | 0.7% (Viper SRT 10), 1.3% (RUF Rturbo) | light, small and slippery | no: a tie of four with the Viper SRT-10 Coupe, seven cars within 2.9% |
| C | TVR T440R | 2.6% (TVR Sagaris) | small, slippery body: 2.9%; more power: 2.2% | yes, at every setting |
| D | RUF RGT | 0.4% (RUF RK Spyder) | a tie of four, with the Countach and the Aston V8 Vantage | no |
| E | Nissan Skyline R34 | 2.3% (Pontiac GTO) | four driven wheels: 3.4%; weight: 1.6% | yes, at every setting |
| F | Lexus LS 600h L | 2.9% (Alfa GT 300 hp) | power: 21.2%; drive factor: 14.9%; four driven wheels: 1.3% | yes in practice, its runs are quicker still |
| G | Shelby Daytona Coupe | 5.7% (Lamborghini Miura) | drive factor 0.85 against 0.65: 6.2%; weight: 2.0% | yes |

In the events for classes D to G only one car a class was ever used in the runs whose car is known. The records there prove that these cars are quick, not that nothing is quicker. In class D that matters.

## The dealer's bars mislead

- **Handling** is a number for the shop. Nothing in the driving code reads it.
- **0-100** is for show too, and ends where most races begin. The code uses the drive factor. Three cars stand out, more than 5% off in time and more than 8% in the factor: the Shelby Daytona (shown 4.1 s, simulated 3.6), the Farboud (3.8 / 3.5) and the Alfa GT 300 hp (5.9 / 6.5).
- **The last kit isn't always the best.** For the Corvette Z06, the Viper SRT-10 Coupe and both Pagani Zondas kit 2 is 1 to 3% quicker than kit 3 in the simulation, because kit 3 takes away drive factor.

## Class B: car or driver?

Two runners in the same car on the same event differ by 1.6% in the middle. That is as much as the leading class B cars differ. "First at" counts how many of nine settings of the simulated driver put the record car ahead of the other cars known from runs there (Rturbo, Z06, Viper SRT 10, Noble M400 and the class C car T440R, which may enter some).

| Event | Record car | Against the best of the others | First at |
|---|---|---|---|
| The Big Challenge | T440R | 3.2% ahead | 9 of 9 |
| 170 mph on a winding route | Viper | 3.0% ahead | 9 of 9 |
| 190 mph in heavy traffic | Rturbo | 2.4% ahead | 9 of 9 |
| 180 mph downtown | Viper | 1.4% ahead | 8 of 9 |
| 180 mph on a winding route | Rturbo | 1.2% ahead | 5 of 9 |
| The Forbidden Fall | Rturbo | 1.2% ahead | 9 of 9 |
| Ring of Speed | Rturbo | 0.7% ahead | 8 of 9 |
| The Infernal Descent | Rturbo | 1.2% behind | 0 of 9 |
| Kart Race | Z06 | 1.3% behind | 0 of 9 |
| Rival Sisters | Z06 | 1.4% behind | 0 of 9 |
| Head to head is the only way | Z06 | 1.5% behind | 0 of 9 |
| The Narducci Loop | Rturbo | 1.6% behind | 0 of 9 |
| Beach Route | Rturbo | 1.9% behind | 0 of 9 |

So on the last six the simulation expects another car to do better in the same hands.

## Worth a try

These beat the record car at all nine settings, and no known run has used them there:

| Event | Try | Instead of | Gain |
|---|---|---|---|
| Beach Route | TVR T440R | Rturbo | 2.0 to 4.2% |
| The Narducci Loop | Viper SRT 10; Farboud | Rturbo | 1.0 to 4.3%; 0.8 to 5.6% |
| Beat the clock | Koenigsegg CCR | Saleen S7 | 1.2 to 2.6% |
| Head to head is the only way | Viper SRT 10 | Z06 | 0.9 to 1.8% |
| Rival Sisters | Viper SRT 10 | Z06 | 0.7 to 1.9% |
| Kart Race | Viper SRT 10 | Z06 | 0.4 to 1.6% |
| Ring of Speed | Farboud | Rturbo | 0.3 to 3.0% |
| The Infernal Descent | Viper SRT 10 | Rturbo | 0.2 to 3.4% |

On the Xbox 360 the Triumph Daytona 995i (DLC Volume 6) should also beat the Speed Triple in Triumph Day and Triumph time attack, by about 11%. The PC version never had it, and both records are PC runs.

## The Farboud: a hidden gem, or a flaw?

The Farboud Supercharged GTS comes first in class B here and stands in no known run.

- **For it**: in 2007 Falco_du_Gento timed 63 cars on one track, nearly all with kit 3, and the Farboud was the quickest of class B: 1:34.58, against 1:34.73 for the RUF Rturbo and 1:37.00 for the Viper SRT 10, the eighth of the class. He named the first of each class [in a forum](https://www.jeuxvideo.com/forums/1-10690-264666-1-0-1-0-0.htm); the times are from search excerpts of his lost blog. A Spanish [guide of 2007](https://www.mediavida.com/foro/juegos/faq-test-drive-unlimited-278419) names it too.
- **Against it**: its drive factor is 9% higher than its shown 0-100 stands for. If the shown figure were right, it would be fifth. The code reads the factor, not the shown figure.
- **It is slow off the line**: 1 to 8% behind in the four class B sprints.

What would settle it: one driver, The Narducci Loop, the Farboud and the Rturbo, both with kit 3. The simulation expects the Farboud 3 to 4 s ahead (1.5 to 10.8 s over its nine settings), the 2007 laps under half a second.

## Don't trust: the Caterham CSR 260

The 2007 test has it 10% slower than simulated, the only car of 62 that far off. The simulation knows crests, but no bumps and no contact, which throw a light car about most.

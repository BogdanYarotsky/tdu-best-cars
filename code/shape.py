"""Which roads are twisty and which are fast, by the road's own shape: degrees of bends per km of the line driven, left and right added up, laps counted as driven.
`road`: curvature (1/m, evenly spaced, about 4 m), lap_start (index where the second lap begins, 0 without laps), laps."""
import math
TWISTY, FAST = 200, 110   # a right-angle bend every 450 m or more often; every 800 m or less often. What lies between is in neither list
def bends(road):
    k = [abs(x) for x in road['curvature']]; a = road['lap_start'] or len(k); again = road['laps'] - 1 if road['lap_start'] else 0
    return 1000 * math.degrees((sum(k[:a]) + again * sum(k[a:])) / (a + again * (len(k) - a)))
def kind(road): b = bends(road); return 'twisty' if b >= TWISTY else 'fast' if b <= FAST else ''

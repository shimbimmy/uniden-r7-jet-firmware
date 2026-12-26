# Features

[← Back to the front page](../README.md)

Everything in version 3.5 (build 233), plus what the coming 3.6 adds, marked 🆕. With the [installer](INSTALLER.md) you can change colors, texts, visitors and more. Pictures are in the galleries: [horizons](HORIZONS.md), [visitors](VISITORS.md), [roadside](ROADSIDE.md), [alerts and screens](ALERTS.md), [driving](MOTION.md).

## Driving view
- Ground grid that moves at your real GPS speed and stops when you stop.
- Leans into turns, softer at low speed, and level again after about two seconds.
- The nose dips when you brake and lifts when you speed up.
- The horizon sinks when you climb and rises when you descend. A triangle next to the altitude shows which.
- Speed lines above 70 mph, more and longer the faster you go.
- All of it with clips and numbers: [It moves with you](MOTION.md).
- After a start, the compass and skyline swing smoothly to your first direction.

## Home screen
- Large speed box, in mph or km/h.
- Compass tape, clock and altitude. Uniden's display settings for speed, compass, altitude and voltage all have their own layout.
- Detection mode: highway, city or advanced.
- A jet HUD with a gunsight in the middle.

## Sky and seasons
- Day, sunset and night by GPS date and time, fading into each other.
- The moon shows its real phase.
- Stars, a planet and a dim Milky Way at night.
- Snow from December to February by date, about 60 seconds in every 10 minutes. It settles on peaks, roofs and roadside things.

## Horizons
| Horizon | Landmark | What moves |
| --- | --- | --- |
| Mountains | Big peak | Mist, waterfall, cabin lights and smoke |
| City | Glass tower and cable bridge | Windows, beacons |
| Neon city | Twin towers with a halo | Signs, holograms, traffic, searchlights |
| Volcano | The volcano | Lava, smoke, eruptions |

One is picked by chance at every start and stays on every screen until power-off.

## Roadside
27 things in five sets, plus reflectors and lava cracks. They sit on both sides in random order and pass at your real speed.

## Visitors
42 visitors with varieties, dealt from a shuffled deck about every 42 seconds.

🆕 Many are [drawn again](VISITORS.md#what-36-draws-better), with trails, light on the road, reflections and shimmering hot air.

| When | Visitors |
| --- | --- |
| By day | Balloons, rainbow, falcon, bald eagle, geese, dogfight, jet formation, solar eclipse, bigfoot, sandstorm, stampede |
| By night | Black hole, northern lights, comet, fireball, shooting stars, meteor shower, dragon, wingless dragon, space station, bats, thunderstorm, lunar eclipse, freight train, passenger train, UFO takes the cow, UFO brings it back |
| Any time | B-2, wingman, helicopter, airliner, rocket launch, banner plane, street race, formula car, police chase, sandworm, shark fin, tornado |
| Special | Wolf (full moon), ghosts (3 to 4 AM), fireworks (July 4 and January 1) |

## Alerts
- **Radar:** X, K, Ka, MRCD, Gatso RT3, Gatso RT4 and POP, with frequency, strength and direction.
- **A different jet for X, K and Ka.**
- **Radar scope:** an arrow for front, side or rear, a dot that slides in as the signal grows, and a beam that turns faster. [How to read it](ALERTS.md#the-radar-scope).
- 🆕 The jet turns away in full 3D with burners and flares, and leaves a trail when it flies off.
- **INBOUND, LOCKED, OUTBOUND and CLEAR** tell you which way it is going.
- **CLEAR:** when the signal is gone, [the jet of that band flies away](ALERTS.md#clear-the-jet-flies-away).
- **Several signals:** the strongest gets the big jet, the others a list with band, direction and strength.
- **Laser** with the name of the gun and your speed.
- **Speed and red light cameras** with the distance.
- **Overspeed** with your speed.
- **Marked spots** with the distance, announced once.
- **Steady on jumpy signals:** the jet waits about a second before it turns away, and flares do not repeat for about six.

## Mute
- Muted signals look calm: cyan for ones your mute memory knows.
- Cards for mute on, mute off, mute memory saved, auto mute, delete and deleted.
- Two presses on a friendly signal delete it from the mute memory and bring the alert back.

## Start-up
- A 2.7 second film with a jet, a galaxy and the SHIMRADAR name. Any signal or button ends it. 🆕 A new film with a take-off.
- A self test that flies every band in and out, with Uniden's own sounds, voices and timing.
- A GPS search screen and cards for GPS found and lost.

## Make it yours
The [installer](INSTALLER.md) changes eight things without touching the code: HUD color, start-up name, banner texts, background, sky, snow, visitors and build number.

## Kept as Uniden made it
- Every beep, voice and volume step.
- The GPS chip's own code.
- Radar and laser detection, filters, settings and menus.

## Under the hood
- About 20 pictures a second. All the numbers are in [PERFORMANCE.md](PERFORMANCE.md).
- The picture shifts slightly over time to protect the OLED from burn-in.
- The extra memory is checked at every start. If it is damaged, the theme falls back to the plain hills and the older visitors, and alerts keep working.

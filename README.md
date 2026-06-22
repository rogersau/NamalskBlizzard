# Namalsk Blizzard Hearing

A small DayZ/Namalsk Survival compatibility mod. It progressively muffles
ordinary AI noise during Namalsk's `Blizzard` event. Infected can still hear
gunshots, explosive grenades, explosions, and projectile impacts.

## Blizzard hearing curve

- **Buildup (`INIT`)**: hearing fades smoothly from its normal weather-adjusted
  level to 35% of that level.
- **Full blizzard (`MID`)**: hearing fades from the buildup value to the peak
  value over the first 60 seconds, matching Namalsk's peak-wind ramp.
- **Blizzard ending (`END`)**: hearing fades smoothly back from zero to the
  normal weather-adjusted level.

The 35% buildup value is an additional multiplier. DayZ's normal snowfall
attenuation still applies, so actual hearing near the end of the buildup can
be slightly below 35%.

## Server configuration

The first server start creates
`$profile:NamalskBlizzardHearing/Settings.json`:

```json
{
    "ConfigVersion": 1,
    "CacheIntervalSeconds": 1.0,
    "BuildupEndMultiplier": 0.35,
    "PeakMultiplier": 0.0,
    "PeakFadeSeconds": 60.0,
    "RespectNamalskNightSensoryPolicy": true,
    "DebugLogging": false
}
```

Multipliers use `1.0` for normal hearing and `0.0` for complete suppression.
Restart the server after changing the file. Blizzard state is evaluated once
per `CacheIntervalSeconds` rather than once for every emitted sound.

## Optional NamalskNight integration

When NamalskNight begins fading a daytime Blizzard into its lighter night
ambience, it exposes `NamalskNightGetInfectedSenseRelease()`. This mod detects
that method without requiring NamalskNight and progressively restores ordinary
hearing over the same fade. The generic sensory-release value can also be used
by a future infected-visibility mod to decide whether Blizzard blindness should
remain active.

## What is muted during a blizzard

- walking, running, sprinting, landing, rolling, and climbing noise
- player voice noise
- animation and inventory interaction noise
- doors and fences
- other scripted ambient noises that use DayZ's weather-noise helper

Visual detection, direct contact, damage, and existing infected aggro are not
changed. The mod prevents new hearing-based aggro; it does not calm an infected
that already has a target.

Explosive grenades use DayZ's explosion path and remain audible. Smoke grenades
use the ordinary scripted-noise path and are therefore muted during a blizzard.

## Build

The source directory must be mounted at this P-drive prefix:

```text
P:\NamalskBlizzardHearing
```

1. Copy or junction this repository to `P:\NamalskBlizzardHearing`.
2. In DayZ Tools, open Addon Builder.
3. Set **Addon source directory** to `P:\NamalskBlizzardHearing`.
4. Set an output directory such as
   `P:\NamalskBlizzardHearingBuild\@NamalskBlizzardHearing\Addons`.
5. Pack the addon and copy `mod.cpp` beside the built `Addons` directory.
6. Sign the PBO for public-server use.

## Server installation

This is a server-side-only mod. It changes server-authoritative AI noise,
defines no replicated state, and contains no client assets or UI. Clients do
not need to subscribe to or load it.

Install it with `-serverMod`, after Namalsk Survival:

```text
-mod=@Namalsk Island;@Namalsk Survival
-serverMod=@NamalskBlizzardHearing
```

Copy `NamalskBlizzardHearing_v1.bikey` from the release package's `Keys`
directory into the DayZ server's root `keys` directory when signature
verification is enabled.

## Verification checklist

Test with an unalerted infected in each case:

1. No blizzard: sprinting and opening a door should alert it normally.
2. Blizzard buildup: sprinting should become progressively harder to hear.
3. Full blizzard: sprinting and nearby doors outside its vision should not
   alert it.
4. Full blizzard: firing an unsuppressed weapon should alert it.
5. Full blizzard: detonating a frag grenade should alert it.
6. Blizzard ending: ordinary hearing should return progressively.

The authoritative blizzard test is
`NamEventManager.GetInstance().IsEventActive(Blizzard)`, matching Namalsk
Survival's current event API.

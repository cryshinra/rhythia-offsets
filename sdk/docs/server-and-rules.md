# Server code and enforcement: evidence report

Checked: 2026-10-30. Target: Capo Games' Steam Rhythia, app 2250500, not the separate Godot project.

## Server source

No matching public server implementation was found in the [Capo Games organization](https://github.com/Capo-Games). Its public repositories include library forks, branding and policies. This establishes what was publicly listed during this review, not that no other repository can exist. The organization's [licensing overview](https://github.com/Capo-Games/policy) explicitly distinguishes open and proprietary projects; an open-source policy does not make every product open source.

The [Rhythia GitHub organization](https://github.com/Rhythia) explicitly disclaims affiliation with Capo Games, Steam Rhythia and rhythia.com. Its Godot client is not evidence for the Steam server implementation.

The local executable and address catalog expose client-side data. They do not contain a verified copy of the remote server, its deployed configuration, database or moderation decisions. No server source was recovered or reconstructed in this SDK.

## Published enforcement rules

The official [Rules & Punishments](https://www.rhythia.com/rules) prohibit gameplay automation, autoplay/replay bots, macros, speed changes and modifications that provide an advantage. They also prohibit account sharing, alternate accounts and boosting.

| Published category | Examples listed by the service | Effect | Earliest ordinary appeal |
| --- | --- | --- | --- |
| Silence | Abusive chat | Chat disabled | No cooldown |
| Restricted | Multiple accounts, sharing, boosting others | Score submissions and some interaction disabled | 3 months |
| Excluded | Cheating, receiving boosting, client/site/driver modifications | Online access disabled | 6 months |
| Excluded, other matters | Non-client violations | Online access disabled | 1-12 months; ask support |

These are examples, not deterministic detection rules or automatic expiry dates. Serious violations can receive permanent termination. The page says automated punishments receive daily review; for suspected mistakes it asks users to wait 24 hours, then contact support from their account email. Only staff can establish an individual case's actual reason. [Source](https://www.rhythia.com/rules).

## What remains unknown

| Question | Finding |
| --- | --- |
| Exact replay/cursor/timing checks and thresholds | Not disclosed by the inspected public sources |
| Anti-cheat model, feature weights or detector source | Not obtained |
| Which detector caused a particular ban | Requires the service's case record or support response |
| Whether a third-party reader is permitted | Not established by a successful local memory read |
| HWID, Steam ID, IP or browser fingerprint used for enforcement | Not established by this SDK or its gameplay offsets |
| A guaranteed undetectable or ban-safe configuration | Not established; no such claim is made |

The [Privacy Notice](https://www.rhythia.com/privacy) describes internal user identifiers and limited gameplay/technical records, including scores, rankings, error logs and version information. It does not specify a complete anti-cheat payload or ban-decision pipeline. Absence of a particular identifier in this notice is not evidence that the server never observes it. The current [Terms of Service](https://www.rhythia.com/terms) cover the client, website and affiliated infrastructure, but do not publish the anti-cheat implementation.

## Research scope

This review used public pages and the existing local build-specific offset catalog. SDK validation read a paused map. No account experiments, fabricated score submissions, server probes, credential extraction or anti-cheat bypass tests were performed. Public policy and observed client layout are kept separate from unknown server behavior.

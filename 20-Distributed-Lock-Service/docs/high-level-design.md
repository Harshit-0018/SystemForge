# Distributed Lock Service · HLD brief

**Coordination under failure**

Start with the [single-process scenario](requirements.md). Identify the authoritative state and sketch the smallest deployment that preserves the rule. Describe what could break if a second process handled the same input. Document the trade-off before adding infrastructure.

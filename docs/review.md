# Design review checklist

- [ ] Can a reader predict the result from concrete inputs?
- [ ] Which object owns each rule? Can another object bypass it?
- [ ] What changes if two requests arrive together?
- [ ] Does the sequence diagram preserve the same state as the example?
- [ ] Which failure justifies each new component?
- [ ] Once implemented, does a repeatable test check the example?
- [ ] Does each published replay point to the matching source revision?

# Arena

![Technical stack](../screenshots/07-architecture.png)

```mermaid
flowchart TD
  A["Keyboard input"] -->|choice| B["Game modes"]
  B["Game modes"] -->|duel| C["Battle engine"]
  C["Battle engine"] -->|action| D["Character types"]
```

These are excerpts of recorded console output. The narrow view illustrates wrapping. No mobile port or online play.

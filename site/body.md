A tape echo with three virtual machines. TAPE HEAD selects Fixed (one of
three playback heads, at 1:3:6 spacings), Multi (two heads, 240 ms–1.2 s) or
Single (the sliding record head, at double or normal speed), and MODE selects
the A/B/C variant of each.

The tape channel records through a highpass, a bias shelf and tanh saturation,
then plays back through a fractional-delay head with wow, flutter, crinkle and
filtered hiss. Tape age is a low-pass inside the feedback loop, so it
accumulates with every pass, while the head bump and bias shelves sit outside
it. The spring reverb is a dispersive allpass chain into damped combs.

Single C is a sound-on-sound loop: the record head is always on, TAP twice to
set the splice length (up to 10 s at double speed or 20 s at normal), and CLEAR
mutes the record head so the loop erases as it passes.

## Deviations

The tape model is ours, not the pedal's. The loop runs at unity feedback
without the original's double-speed pitch shift, the A/B tape content is not
carried into C, and TAP is desktop-only (mod-ui sets SOS LENGTH directly).
Every range and estimate is listed in the README.

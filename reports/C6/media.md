# Session audio and focus

Call `bindMedia(session, context)` from a user gesture before constructing either guest. Give the session its own AudioContext and await the returned close function at shutdown. The binding converts interleaved unsigned 8-bit and signed 16-bit PCM to Web Audio channel buffers and supports DirectSound playback, buffer updates, position, looping, frequency, volume and pan. A decoder feeding the Bink adapter supplies stereo signed 16-bit little-endian audio at 44.1 kHz. Movie queues are isolated by clip handle. Seeking or closing discards queued sound.

Loss of window focus or page visibility clears held keys, suspends the context and freezes the session clock. The startup host waits at its next import until the page is active again. Callers must use the session clock for elapsed time. The binding targets a browser window. The current Node diagnostic uses a virtual clock and a local FFmpeg decoder.

Run `node tests/media.mjs` to check the guest DirectSound slots and movie output against a simulated audio device. The test verifies a 500 ms focus interruption, cursor continuity, rate reset, gain, pan, seek, release, split stereo samples, clip pause, resume and shutdown. The test uses synthetic buffers. It does not establish audible playback quality, music selection, gapless streaming, physical browser focus changes or A/V sync in a full game.

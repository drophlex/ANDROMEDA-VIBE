# The trailer

`docs/video/ANDROMEDA-VIBE-trailer.mp4` – the Vibe itself (the released `.wasm`, run block by block): every sound is ANDROMEDA's own,
and the display, the stage and the pads are what it drew.

    python3 score.py                                 # score.json: the button presses, knob turns and parameter moves
    node render.mjs andromeda.wasm score.json      # vibe.wav, screen.mkv, stage.mkv, pads.json
    # master: compressor, limiter, loudnorm -> mix.wav
    python3 compose_andro.py      # picture.mkv (pip install cairocffi opencv-python soundfile)

"""CPU-only measurements the stdlib cannot make. The one gen_*.py that is not
stdlib: it is run with a Python that has torch, transformers, numpy and
faster-whisper (GEN_PYTHON), and the other steps go on without it if there is
none.

    python gen_probe.py request.json result.json

request: {"asr": [wav], "embed": [wav], "tags": [wav]}
result:  {"asr": {wav: text}, "embed": {wav: [unit vector]},
          "tags": {wav: {"music": p, "speech": p}}}

Speaker vectors are WavLM x-vectors (microsoft/wavlm-base-plus-sv), music and
speech probabilities are the AudioSet AST tagger's. Results are cached beside
the request by the audio's hash.
"""

import hashlib
import json
import os
import subprocess
import sys

os.environ["CUDA_VISIBLE_DEVICES"] = ""  # never the GPU
os.environ["HF_HUB_DISABLE_IMPLICIT_TOKEN"] = "1"

EMBEDDER = "microsoft/wavlm-base-plus-sv"
TAGGER = "MIT/ast-finetuned-audioset-10-10-0.4593"
RECOGNIZER = "small.en"


def audio(name):
    import numpy as np

    raw = subprocess.run(
        ["ffmpeg", "-v", "error", "-nostdin", "-i", name, "-ac", "1", "-ar", "16000",
         "-f", "s16le", "-"], capture_output=True, check=True).stdout
    return np.frombuffer(raw, np.int16).astype(np.float32) / 32768


def transcriber():
    from faster_whisper import WhisperModel

    model = WhisperModel(RECOGNIZER, device="cpu", compute_type="int8", cpu_threads=4)

    def run(name):
        segments, _ = model.transcribe(audio(name), language="en", beam_size=5,
                                       condition_on_previous_text=False)
        return " ".join(s.text.strip() for s in segments)

    return run


def embedder():
    import torch
    from transformers import AutoFeatureExtractor, WavLMForXVector

    torch.set_num_threads(4)
    extractor = AutoFeatureExtractor.from_pretrained(EMBEDDER)
    model = WavLMForXVector.from_pretrained(EMBEDDER).eval()

    def run(name):
        wave = audio(name)
        if len(wave) < 16000:  # the model wants about a second at least
            import numpy as np
            wave = np.tile(wave, 16000 // max(1, len(wave)) + 1)
        given = extractor(wave, sampling_rate=16000, return_tensors="pt")
        with torch.no_grad():
            vector = model(**given).embeddings[0]
        return [round(float(v), 5) for v in vector / vector.norm()]

    return run


def tagger():
    import torch
    from transformers import ASTForAudioClassification, AutoFeatureExtractor

    torch.set_num_threads(4)
    extractor = AutoFeatureExtractor.from_pretrained(TAGGER)
    model = ASTForAudioClassification.from_pretrained(TAGGER).eval()
    labels = {v: k for k, v in model.config.id2label.items()}

    def run(name):
        given = extractor(audio(name), sampling_rate=16000, return_tensors="pt")
        with torch.no_grad():
            p = torch.sigmoid(model(**given).logits[0])
        return {key: round(float(p[labels[label]]), 4)
                for key, label in (("music", "Music"), ("speech", "Speech"))}

    return run


def main():
    with open(sys.argv[1]) as fh:
        request = json.load(fh)
    cache_path = os.path.join(os.path.dirname(os.path.abspath(sys.argv[2])), "probe-cache.json")
    cache = {}
    if os.path.exists(cache_path):
        with open(cache_path) as fh:
            cache = json.load(fh)

    def save():
        with open(cache_path + ".part", "w") as fh:
            json.dump(cache, fh)
        os.replace(cache_path + ".part", cache_path)

    result = {}
    for kind, make in (("asr", transcriber), ("embed", embedder), ("tags", tagger)):
        run, out = None, {}
        for number, name in enumerate(request.get(kind, ()), 1):
            with open(name, "rb") as fh:
                key = kind + ":" + hashlib.sha1(fh.read()).hexdigest()
            if key not in cache:
                run = run or make()
                cache[key] = run(name)
                if number % 25 == 0:
                    save()
                    print(kind, number, len(request[kind]), flush=True)
            out[name] = cache[key]
        result[kind] = out
        save()
    with open(sys.argv[2], "w") as fh:
        json.dump(result, fh)


if __name__ == "__main__":
    main()

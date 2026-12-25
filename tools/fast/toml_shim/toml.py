"""The part of the `toml` package decomp-permuter uses, from the standard library."""

import tomllib


def load(f):
    return tomllib.loads(f.read())


def loads(text):
    return tomllib.loads(text)

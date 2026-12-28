"""Input checks for the P2MR Python reference implementation.

These helpers make sure a Merkle path or a leaf version is never silently
mapped to a different leaf. They raise ValueError on any out-of-range input.
"""


def _require_int(value, name):
    # bool is a subclass of int, but True/False are never a valid path or version.
    if isinstance(value, bool) or not isinstance(value, int):
        raise ValueError("%s must be an integer" % name)


def check_leaf_version(leaf_version):
    """Return leaf_version if it is an even integer in 0..254, else raise."""
    _require_int(leaf_version, "leaf version")
    if leaf_version < 0 or leaf_version > 254:
        raise ValueError("leaf version must be in 0..254")
    if leaf_version & 1:
        raise ValueError("leaf version must be even")
    return leaf_version


def check_path(path, depth):
    """Return path if it fits in `depth` bits (and is not negative), else raise.

    A path selects one branch per level, so a leaf at depth d accepts only
    values in 0 .. 2**d - 1. A depth-0 leaf accepts only 0.
    """
    _require_int(path, "path")
    _require_int(depth, "depth")
    if depth < 0:
        raise ValueError("depth must not be negative")
    if path < 0:
        raise ValueError("path must not be negative")
    if path >> depth != 0:
        raise ValueError("path has bits set above the leaf depth")
    return path

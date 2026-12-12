"""Return the bytes of a regular, bounded compiler output file."""
import os
import stat
import sys

ASSEMBLY_LIMIT = 4 * 1024 * 1024


def read_assembly(path):
    fd = os.open(path, os.O_RDONLY | os.O_NOFOLLOW | os.O_NONBLOCK)
    with os.fdopen(fd, "rb") as stream:
        info = os.fstat(stream.fileno())
        if not stat.S_ISREG(info.st_mode) or not 0 < info.st_size <= ASSEMBLY_LIMIT:
            raise ValueError("expected a nonempty regular .s file of at most 4 MiB")
        data = stream.read(ASSEMBLY_LIMIT + 1)
    if not 0 < len(data) <= ASSEMBLY_LIMIT:
        raise ValueError("assembly is empty or exceeds 4 MiB")
    return data


if __name__ == "__main__":
    try:
        sys.stdout.buffer.write(read_assembly(sys.argv[1]))
    except (OSError, ValueError) as exc:
        sys.exit(f"cannot read generated assembly: {exc}")

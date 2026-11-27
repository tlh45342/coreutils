# coreutils

This is not GNU coreutils. It is a generic first-pass collection of utilities for UNIX-like projects.

## T32 build

Install t32-cc, t32-as, t32-ld, Guppy, GNU Make and Python on PATH.
Install crt0-blackjack.o and libt32.a in ~/.local/lib/t32 (or set T32_LIBDIR).

Run `make deb` to create build/coreutils-t32.deb, containing /usr/bin/uname.
Run `make clean` to remove generated files.

The initial uname port reads /etc/hostname and reports unknown release/version until a kernel uname syscall is available.

## GitHub Actions

The manually dispatched Build T32 Coreutils workflow requires a trusted Windows self-hosted runner labeled t32-sdk with the SDK and tools installed for its account. No runner is provisioned by this repository. Do not expose a personal development machine to untrusted workflows. A dedicated isolated runner or GitHub-hosted runner with a published SDK is preferred.

The workflow uploads coreutils-t32.deb as an Actions artifact.

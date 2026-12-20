# Tetrisphere

A byte-matching decompilation of Tetrisphere (USA) for the Nintendo 64, done with
the aid of Fable 5 and GPT-6 Astra.

The build reproduces the original ROM exactly. Work toward full semantic recovery
and readability is ongoing.

## Building

### 1. Prerequisites

**macOS** (with [Homebrew](https://brew.sh)):

```sh
xcode-select --install
brew install git make mips-linux-gnu-binutils python
```

**Ubuntu / Debian** (including WSL):

```sh
sudo apt-get install git build-essential binutils-mips-linux-gnu python3 curl
```

### 2. Clone

```sh
git clone https://github.com/jnmartin84/tetrisphere.git
cd tetrisphere
```

### 3. Supply the ROM

Place your own big-endian USA ROM in the repository root as `tetrisphere.z64`.
The ROM is not included.

- Size: 8,388,608 bytes
- SHA-256: `f7cbc93ac273488bfb89955ab6ae9b60c730907872107a67a56b945e8579ef87`

### 4. Build

```sh
make tools
make -j4
```

`make tools` downloads and verifies the IDO 5.3 compiler for your host (macOS
Intel/Apple Silicon, Linux x86-64/ARM64) and builds the host tools. `make` then
extracts the required binary inputs from your ROM, builds, and checks every
byte of the result. A successful build ends with `FULL ROM MATCH`.

The rebuilt ROM is `build/tetrisphere.us.z64`. `make clean` removes build
output; `make distclean` also removes the extracted ROM inputs.

# Eepsite

A portfolio website built with **C++** using the *Crow framework* and *Mustache templates*.

## Requirements

To build this project, you need a **C++** compiler and the *Asio library* for networking.

**Install dependencies on Debian/Ubuntu:**
```bash
sudo apt-get update
sudo apt-get install g++ libasio-dev git
```

## Installation & Setup
1. **Clone the repository:**
```bash
git clone https://github.com/ricky-i2p/eepsite.git --branch v2.0
cd eepsite
```

2. **SHA-256 checksum:**

To display the correct **SHA-256** checksum for the release on the homepage, ensure the release archive (`v2.0.tar.gz` or `v2.0.zip`) is placed in the *root* directory of the project. You can download the archive from any of the following ***mirrors***.

**For '.tar.gz' (Linux/MacOS):**
```bash
# Eepsite
wget http://ricky.i2p/static/source-code/eepsite/v2.0/v2.0.tar.gz
wget http://fimztf32o5uhzun5ihjeqg2uyqd7o55qbu5oq3b5oyxfzi3py75q.b32.i2p/static/source-code/eepsite/v2.0/v2.0.tar.gz

# Onion
wget http://icomll4qghr66chpjps33hulawban5n7c7b4mmsz52stbscya7nhjoid.onion/static/source-code/eepsite/v2.0/v2.0.tar.gz

# GitHub
wget -O v2.0.tar.gz https://github.com/ricky-i2p/eepsite/archive/refs/tags/v2.0.tar.gz

# Codeberg
wget -O v2.0.tar.gz https://codeberg.org/ricky-i2p/eepsite/archive/v2.0.tar.gz

# GitLab
wget -O v2.0.tar.gz https://gitlab.com/ricky-i2p/eepsite/-/archive/v2.0/eepsite-v2.0.tar.gz
```

**For '.zip' (Windows/Universal)**
```bash
# Eepsite
wget http://ricky.i2p/static/source-code/eepsite/v2.0/v2.0.zip
wget http://fimztf32o5uhzun5ihjeqg2uyqd7o55qbu5oq3b5oyxfzi3py75q.b32.i2p/static/source-code/eepsite/v2.0/v2.0.zip

# Onion
wget http://icomll4qghr66chpjps33hulawban5n7c7b4mmsz52stbscya7nhjoid.onion/static/source-code/eepsite/v2.0/v2.0.zip

# GitHub
wget -O v2.0.zip https://github.com/ricky-i2p/eepsite/archive/refs/tags/v2.0.zip

# Codeberg
wget -O v2.0.zip https://codeberg.org/ricky-i2p/eepsite/archive/v2.0.zip

# GitLab
wget -O v2.0.zip https://gitlab.com/ricky-i2p/eepsite/-/archive/v2.0/eepsite-v2.0.zip
```

## Building & Running
Compile the project using `g++`. The `-I./include` flag ensures the compiler finds the `crow.h` header in the current directory.

**Compile:**
```bash
g++ -I./include main.cpp -lpthread -o eepsite
```

**Run:**

By default, the server runs on port **8080**:
```bash
./eepsite
```

To run the server on a **custom port** (e.g., `5050`), pass the port number with a `--` prefix:
```bash
./eepsite --5050
```

> Once running, open your browser and navigate to:
`http://127.0.0.1:8080` (or your chosen custom port)
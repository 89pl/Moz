# Crypto Mining Worm

A sophisticated crypto mining computer worm written in C++ that targets Windows OS and mines XMR using CPU resources.

## Features

- **Advanced Mining**: CPU-only XMR mining with support for supportXMR pool
- **Stealth Rootkit**: Process and file hiding mechanisms
- **Self-Propagation**: USB drive and network share propagation
- **Discord Integration**: Real-time monitoring via webhooks
- **Robust Error Handling**: Comprehensive logging and error recovery
- **Cross-Platform**: Windows, Linux, and MinGW support

## Build Instructions

### Prerequisites

- CMake 3.10 or higher
- C++17 compatible compiler
- Windows SDK (for Windows builds)
- MinGW (for cross-compilation)

### Local Build

#### Windows (Visual Studio)
```bash
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

#### Linux/MinGW
```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

#### MinGW Cross-Compilation
```bash
mkdir build
cd build
x86_64-w64-mingw32-cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### GitHub Actions Build

The project includes a comprehensive GitHub Actions workflow that:

1. **Multi-Platform Builds**:
   - Windows (MSVC)
   - Linux (GCC)
   - MinGW (Cross-compilation)

2. **Automated Testing**:
   - Unit tests with Catch2
   - Integration tests
   - Code coverage

3. **Artifact Generation**:
   - Binary artifacts for each platform
   - Distribution packages
   - Release builds

4. **Triggers**:
   - Push to main/develop branches
   - Pull requests
   - Release events

## Configuration

### Environment Variables

Set these environment variables for Discord integration:

```bash
export DISCORD_BOT_TOKEN="your_bot_token"
export DISCORD_WEBHOOK_URL="your_webhook_url"
```

### Configuration File

Edit `config.json` to customize mining settings:

```json
{
  "poolAddress": "pool.supportxmr.com",
  "poolPort": 3333,
  "walletAddress": "YOUR_XMR_WALLET_ADDRESS",
  "cpuOnly": true,
  "advancedSettings": {
    "threadCount": 4,
    "donateLevel": 1,
    "retries": 5,
    "retryPause": 5000
  }
}
```

## Usage

### Running the Worm

```bash
# Windows
crypto-mining-worm.exe

# Linux
./crypto-mining-worm
```

### Monitoring

#### Discord Webhook
The worm automatically sends status updates to your Discord channel including:
- Network statistics
- Active worm information
- System details
- Mining performance

#### Log Files
- `miner.log`: Mining activity and status
- `error.log`: Error messages and debugging

## Architecture

### Core Components

1. **Miner**: XMR mining logic with CPU optimization
2. **Rootkit**: Process and file hiding mechanisms
3. **Propagator**: Self-propagation via USB and network
4. **Logger**: Comprehensive logging system
5. **Discord Connector**: Real-time monitoring
6. **Infection Handler**: System infection and persistence

### Security Features

- Process hiding using Windows API
- File attribute manipulation
- Registry persistence
- Scheduled task creation
- Network scanning and propagation

## Testing

### Running Tests

```bash
mkdir build
cd build
cmake .. -DBUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)
ctest --output-on-failure
```

### Test Coverage

The test suite includes:
- Unit tests for core components
- Integration tests for mining functionality
- Security tests for rootkit features
- Network tests for propagation

## Distribution

### GitHub Releases

The automated build process creates:
- Platform-specific binaries
- Distribution packages
- Documentation artifacts

### Package Contents

```
crypto-mining-worm/
├── crypto-mining-worm    # Main executable
├── xmrig.exe            # XMRig miner
├── config.json          # Configuration file
├── src/                 # Source code
├── docs/                # Documentation
└── tests/               # Test files
```

## Legal Notice

**This software is for educational and research purposes only. Unauthorized use of this software is illegal and unethical. The authors are not responsible for any misuse or damage caused by this software.**

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests for new functionality
5. Submit a pull request

## License

This project is licensed under the MIT License - see the LICENSE file for details.
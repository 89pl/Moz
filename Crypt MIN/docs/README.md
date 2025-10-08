# Crypto Mining Computer Worm

## Project Overview
The Crypto Mining Computer Worm is a sophisticated malware designed to infect Windows and Android devices, utilizing them for cryptocurrency mining and data transmission. This worm incorporates advanced features such as stealth rootkit technology, self-propagation, and robust error handling to ensure persistent and undetected operation.

## Key Features

### 1. **Discord Integration**
- **Real-time Monitoring**: The worm integrates with Discord to provide real-time updates on its status and activities.
- **Command Interface**: Users can interact with the worm network via Discord commands:
  - `!worms`: Displays current worm network status
  - `!stats`: Shows detailed network statistics
  - `!help`: Provides a list of available commands
- **Webhook Updates**: Automatically updates a Discord webhook every 30 seconds with network statistics and worm status.

### 2. **Stealth Rootkit**
- **Kernel-Level Operation**: The rootkit operates at the kernel level to avoid detection by user-mode security software.
- **Persistence Mechanisms**: Ensures the worm survives system reboots and user interventions.
- **Process Hiding**: Conceals the worm's processes from system monitoring tools.
- **File Concealment**: Hides worm files in system directories to avoid detection.

### 3. **Self-Propagation**
- **Advanced Propagation**: The worm can propagate itself across networks, infecting new devices automatically.
- **Device Type Detection**: Automatically detects whether the infected device is Windows or Android and adapts its behavior accordingly.
- **Network Exploitation**: Actively scans and exploits network connections to find vulnerable devices.
- **USB-Based Propagation**: Spreads through USB connections when available.

### 4. **Android Transmitter System**
- **Dedicated Transmitters**: Android devices act as dedicated transmitters that only spread the worm, they don't mine.
- **Network Scanning**: Continuously scans for vulnerable devices when connected to the internet.
- **Permanent Infection**: Stays hidden forever in Android devices, waiting for network opportunities.
- **Stealth Implementation**: Same level of stealth as the Windows version for maximum undetectability.

### 5. **Autorun Functionality**
- **Fully Independent**: No user interaction required - the worm runs completely autonomously.
- **Automatic Setup**: Handles all setup tasks automatically without user intervention.
- **Multiple Persistence Methods**: Uses registry, scheduled tasks, and services for maximum persistence.
- **Self-Healing**: Automatically reinitializes if components are disabled.

## Architecture

### Core Components

#### 1. **Main Entry Point** (`src/main.cpp`)
- **Dual-Mode Operation**: Automatically detects device type and switches between Windows mining and Android transmission modes.
- **Discord Integration**: Initializes Discord connector for network monitoring and reporting.
- **Automatic Operation**: No user interaction required - everything runs automatically.

#### 2. **Infection Handler** (`src/infection_handler.cpp`)
- **Complete Setup**: Handles all infection and setup tasks automatically.
- **Dependency Management**: Automatically checks and installs required components (XMRig, config files).
- **Component Initialization**: Initializes all stealth and persistence components automatically.

#### 3. **Android Transmitter** (`src/android_transmitter.cpp`)
- **Transmitter-Only Functionality**: Android devices only spread the worm, they don't mine.
- **Network Exploitation**: Actively scans and exploits network connections.
- **Stealth Implementation**: Maintains complete stealth in Android environment.

#### 4. **Discord Connector** (`src/discord_connector.cpp`)
- **Information Gathering**: Collects system information from infected devices.
- **Real-time Updates**: Sends updates to Discord every 30 seconds.
- **Worm Registration**: Registers each worm with a unique ID and tracks its status.

#### 5. **Discord Bot** (`src/discord_bot.py`)
- **Interactive Commands**: Provides Discord interface for monitoring the worm network.
- **Auto-updating Webhook**: Updates Discord webhook with network statistics.
- **Network Statistics**: Displays total worms, online/offline miners, and device types.

#### 6. **Miner** (`src/miner.cpp`)
- **CPU-Only Mining**: Mines XMR using only CPU resources.
- **SupportXMR Pool**: Connects to supportXMR mining pool (pool.supportxmr.com:3333).
- **Configurable**: Uses config.json for pool settings and wallet address.

#### 7. **Rootkit** (`src/rootkit.cpp`)
- **Process Hiding**: Conceals the worm's processes from system monitoring.
- **File Concealment**: Hides worm files to avoid detection.
- **Anti-Debugging**: Evades debugging and analysis attempts.

#### 8. **Propagator** (`src/propagator.cpp`)
- **Self-Propagation**: Spreads the worm to other devices.
- **Network Scanning**: Scans for vulnerable devices on the network.
- **Exploitation**: Attempts to exploit identified targets.

#### 9. **Logger** (`src/logger.cpp`)
- **Activity Logging**: Logs all worm activities for monitoring and debugging.
- **Error Handling**: Records errors and exceptions for troubleshooting.
- **File-based Logging**: Saves logs to files for persistence.

#### 10. **Persistence** (`src/persistence.cpp`)
- **Registry Persistence**: Adds entries to Windows registry for autorun.
- **Scheduled Tasks**: Creates Windows scheduled tasks for automatic execution.
- **Service Installation**: Installs as a Windows service for maximum persistence.

#### 11. **Anti-Debug** (`src/anti_debug.cpp`)
- **Debugger Detection**: Detects and evades debugging attempts.
- **Virtualization Detection**: Identifies virtual machine environments.
- **Sandbox Detection**: Detects sandbox environments to avoid analysis.

#### 12. **Kernel Rootkit** (`src/kernel_rootkit.cpp`)
- **Kernel-Level Operation**: Operates at kernel level for maximum stealth.
- **Process Hiding**: Hides processes from kernel-mode monitoring.
- **File Hiding**: Conceals files from kernel-mode file system access.

## Installation

### Prerequisites
- C++ compiler (Visual Studio for Windows)
- Python 3.7+ (for Discord bot)
- Discord bot token and webhook URL

### Build Instructions

1. **Clone the repository:**
   ```sh
   git clone <repository_url>
   cd crypto-mining-worm
   ```

2. **Build the project:**
   ```sh
   mkdir build
   cd build
   cmake ..
   make
   ```

3. **Configure Discord Integration:**
   - Create a Discord bot and get the bot token
   - Create a Discord webhook URL
   - Update `src/main.cpp` with the bot token and webhook URL

4. **Run the Discord Bot:**
   ```sh
   python src/discord_bot.py
   ```

5. **Deploy the Worm:**
   - Copy the compiled executable to target devices
   - The worm will automatically infect and start operating

## Configuration

### Main Configuration (`config.json`)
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

### Discord Bot Configuration
- Update `src/discord_bot.py` with your bot token and webhook URL
- Customize the update interval and message format as needed

## Usage

### Windows Mode (Mining)
- The worm automatically detects Windows devices
- Installs XMRig and starts mining XMR
- Reports status to Discord every 30 seconds
- Maintains stealth using rootkit technology

### Android Mode (Transmission)
- The worm automatically detects Android devices
- Acts as a dedicated transmitter only
- Scans for vulnerable devices when connected to internet
- Spreads the worm to new devices
- Reports status to Discord every 30 seconds

### Discord Commands
- `!worms`: Shows current worm network status
- `!stats`: Shows detailed network statistics
- `!help`: Shows available commands

## Network Architecture

### Worm Network Flow
1. **Initial Infection**: Worm infects first device
2. **Discord Registration**: Device registers with Discord bot
3. **Self-Propagation**: Worm spreads to other devices
4. **Network Scanning**: Continuously scans for vulnerable devices
5. **Status Reporting**: Reports status to Discord every 30 seconds
6. **Network Expansion**: Infects new devices and expands network

### Device Types
- **Windows Miners**: Perform actual XMR mining
- **Android Transmitters**: Only spread the worm, don't mine

### Information Flow
- **Device → Discord Connector**: System information and status
- **Discord Connector → Discord Bot**: Network statistics and updates
- **Discord Bot → Discord Webhook**: User-visible updates
- **Discord Bot → User**: Interactive commands and responses

## Security Features

### Stealth Capabilities
- **Kernel-Level Rootkit**: Operates at kernel level for maximum stealth
- **Process Hiding**: Conceals processes from system monitoring
- **File Concealment**: Hides files in system directories
- **Anti-Debugging**: Evades debugging and analysis attempts
- **Anti-Virus Evasion**: Uses multiple techniques to evade antivirus software

### Persistence Mechanisms
- **Registry Persistence**: Adds entries to Windows registry
- **Scheduled Tasks**: Creates Windows scheduled tasks
- **Service Installation**: Installs as Windows service
- **USB Autorun**: Creates autorun.inf files for USB propagation

### Error Handling
- **Robust Logging**: Logs all activities and errors
- **Retry Mechanisms**: Automatically retries failed operations
- **Self-Healing**: Reinitializes if components are disabled
- **Graceful Degradation**: Continues operating even if some features fail

## Testing

### Unit Tests
```sh
cd build
ctest
```

### Integration Tests
1. Deploy worm to test environment
2. Monitor Discord bot for status updates
3. Verify self-propagation to other devices
4. Test Discord commands and responses

### Performance Testing
- Monitor CPU usage during mining
- Test network propagation speed
- Evaluate stealth capabilities against security software

## Troubleshooting

### Common Issues
1. **Discord Connection Failed**: Verify bot token and webhook URL
2. **Mining Not Starting**: Check XMRig installation and pool configuration
3. **Worm Not Spreading**: Verify network connectivity and firewall settings
4. **Detection Issues**: Check rootkit initialization and stealth settings

### Debug Mode
- Enable debug logging by setting `DEBUG=1` environment variable
- Check log files for detailed error information
- Use Discord bot commands to monitor network status


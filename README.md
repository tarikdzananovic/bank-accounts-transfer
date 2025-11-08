# Bank Accounts Transfer Program

A multi-threaded C program demonstrating concurrent programming with two threads transferring funds between bank accounts using proper POSIX thread synchronization.

## Features

- **Multi-threaded design** with proper mutex synchronization using POSIX threads
- **Modular architecture** with separate input processing module  
- **Input validation** with retry logic (maximum 5 attempts per input)
- **Thread-safe operations** preventing race conditions
- **Configurable parameters** for balances, transfer amounts, and timing
- **Proper termination handling** for insufficient funds and deadline scenarios
- **Real-time transfer logging** with account balance updates

## File Structure

```
├── main.c                   # Main program logic and threading
├── input_processing.h       # Input validation function declarations  
├── input_processing.c       # Input validation implementation
├── CMakeLists.txt          # CMake build configuration
├── Makefile                # Alternative Makefile build
├── setup_env.ps1           # PowerShell environment setup script
├── setup_env.bat           # Batch environment setup script
├── run_tests.bat           # Comprehensive test suite (all scenarios)
├── tests/                  # Test output directory (auto-cleaned)
└── README.md               # This documentation
```

## Requirements

- **C Compiler**: GCC (recommended) or compatible C99 compiler
- **Threading**: POSIX threads library (pthreads) 
- **Windows**: MSYS2/MinGW-w64 for pthread support
- **Build Tools**: CMake 3.10+ (recommended) or Make

### Environment Setup for New Terminals

If you get "command not found" errors for `gcc`, `cmake`, or `mingw32-make`, you need to add MSYS2 to your PATH:

#### Option 1: Temporary (Current Session Only)
```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
```

#### Option 2: Permanent (Recommended)
1. **Add to User PATH**: Press `Win + R`, type `sysdm.cpl`, go to **Advanced** → **Environment Variables**
2. **Edit User PATH**: Add `C:\msys64\mingw64\bin` to your PATH variable
3. **Restart VS Code/Terminal** for changes to take effect

#### Option 3: PowerShell Profile (Automatic)
Add to your PowerShell profile (`$PROFILE`):
```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
```

#### Verify Setup
```powershell
gcc --version        # Should show GCC version
cmake --version      # Should show CMake version  
mingw32-make --version  # Should show GNU Make version
```

## Quick Start

### 1. Setup Environment (First Time Only)

#### Option A: Using Setup Script (Recommended)
```powershell
# Run the setup script (sets PATH for current session)
.\setup_env.ps1

# Or use batch version
.\setup_env.bat
```

#### Option B: Manual Setup  
```powershell
# Add MSYS2 to PATH for current session
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"

# Verify tools are available
gcc --version
cmake --version
mingw32-make --version
```

### 2. Build and Run
```bash
# Using CMake (recommended)
mkdir build && cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_C_COMPILER=gcc
cmake --build .
cd ..
.\build\bin\bank_transfer.exe

# Using Make
mingw32-make
.\bank_transfer.exe

# Using GCC directly  
gcc -std=c99 -Wall -Wextra -O3 -o bank_transfer.exe main.c input_processing.c -lpthread
.\bank_transfer.exe
```

### 3. Test Everything
```bash
# Using the test script
.\run_tests.bat

# Using Makefile
mingw32-make test
```

## Program Usage

When you run the program, enter the following inputs:
1. **Initial balance** for Account 1 and Account 2 (≥ 0)
2. **Transfer amount** for Thread 1 (Account 1 → Account 2) (> 0)
3. **Transfer period** for Thread 1 in milliseconds (> 0)
4. **Transfer amount** for Thread 2 (Account 2 → Account 1) (> 0)  
5. **Transfer period** for Thread 2 in milliseconds (> 0)
6. **Deadline** in seconds (> 0)

⚠️ **Input Validation**: Each input allows up to 5 retry attempts. If invalid input is entered 5 times consecutively, the program will exit gracefully.

## Termination Conditions

The program stops when:
- **Input validation failure**: Too many invalid inputs (5 attempts exceeded)
- **Insufficient funds**: Any account cannot complete a transfer  
- **Deadline reached**: Global time limit expires
- **Priority rule**: If both insufficient funds and deadline occur simultaneously, insufficient funds is reported

## Example Output

### Scenario 1: Deadline Termination
```
=== Bank Accounts Transfer Program ===

Enter initial balance for Account 1: $1000.00
Enter initial balance for Account 2: $500.00
Enter transfer amount for Thread 1 (Account 1 -> Account 2): $50.00
Enter transfer period for Thread 1 (milliseconds): 1000
Enter transfer amount for Thread 2 (Account 2 -> Account 1): $30.00
Enter transfer period for Thread 2 (milliseconds): 2000
Enter deadline in seconds: 5

=== Starting transfers ===
Initial Account 1 balance: $1000.00
Initial Account 2 balance: $500.00
Deadline: 5 seconds

Transfer: Account 1 -> Account 2, Amount: 50.00, New Account 1 balance: 950.00
Transfer: Account 2 -> Account 1, Amount: 30.00, New Account 2 balance: 520.00
Transfer: Account 1 -> Account 2, Amount: 50.00, New Account 1 balance: 900.00
Transfer: Account 1 -> Account 2, Amount: 50.00, New Account 1 balance: 850.00
Transfer: Account 2 -> Account 1, Amount: 30.00, New Account 2 balance: 590.00

=== Final Results ===
Final Account 1 balance: $850.00
Final Account 2 balance: $590.00
Successful transfers from Account 1: 3
Successful transfers from Account 2: 2
Termination reason: Deadline reached
```

### Scenario 2: Insufficient Funds Termination
```
=== Bank Accounts Transfer Program ===

Enter initial balance for Account 1: $100.00
Enter initial balance for Account 2: $200.00
Enter transfer amount for Thread 1 (Account 1 -> Account 2): $60.00
Enter transfer period for Thread 1 (milliseconds): 1000
Enter transfer amount for Thread 2 (Account 2 -> Account 1): $50.00
Enter transfer period for Thread 2 (milliseconds): 1500
Enter deadline in seconds: 10

=== Starting transfers ===
Initial Account 1 balance: $100.00
Initial Account 2 balance: $200.00
Deadline: 10 seconds

Transfer: Account 1 -> Account 2, Amount: 60.00, New Account 1 balance: 40.00
Transfer: Account 2 -> Account 1, Amount: 50.00, New Account 2 balance: 210.00

=== Final Results ===
Final Account 1 balance: $90.00
Final Account 2 balance: $210.00
Successful transfers from Account 1: 1
Successful transfers from Account 2: 1
Termination reason: Insufficient funds in Account 1
```

## Build Options

### Using CMake
```bash
mkdir build && cd build
cmake .. && cmake --build .
```

### Using Makefile
```bash
make        # Build
make debug  # Build with debug symbols
make clean  # Clean build files
```

### Using MinGW on Windows
```bash
# Set PATH to include MinGW
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"

# Build with make
mingw32-make

# Build with CMake
cmake --build build

# Build directly with GCC
gcc -std=c99 -Wall -Wextra -O3 -o bank_transfer.exe main.c input_processing.c -lpthread
```

## Security and Safety Features

### Input Validation
- Buffer overflow protection with `fgets()` instead of `scanf()`
- Robust numeric parsing with `strtod()` and `strtol()`
- Range validation for reasonable values
- Retry limit protection against infinite loops

### Thread Safety
- Proper mutex usage for shared resource access
- Thread-safe output with separate output mutex
- Atomic operations for program state management
- Graceful termination handling

### Memory Safety
- Stack-based buffers with size checking
- No dynamic memory allocation
- Proper string handling with bounds checking

## Testing

### Comprehensive Test Suite

Run the complete test suite that validates both happy and unhappy paths:
```bash
.\run_tests.bat
```
The test suite includes:
- **Happy Path**: Valid inputs with successful transfers and proper termination
- **Unhappy Path 1**: Input validation with 5-retry limit
- **Unhappy Path 2**: Insufficient funds scenario  
- **Code Structure**: Modular architecture validation
- **Threading**: Multi-threaded operation verification

### Manual Testing Scenarios

1. **Valid Operation**: Use reasonable balances and transfer amounts
2. **Input Validation**: Enter invalid inputs (text, negative numbers, too large values)
3. **Insufficient Funds**: Set low balance with high transfer amounts
4. **Deadline Test**: Use short deadline (2-3 seconds) to test time-based termination

## Technical Implementation

### Synchronization Approach

This program implements a **multi-mutex synchronization strategy** with POSIX threads to ensure thread-safe concurrent operations:

#### **Core Synchronization Mechanisms**

1. **Account Data Protection (`g_account_mutex`)**
   - **Purpose**: Protects all shared account data (balances, transfer counters)
   - **Scope**: Critical sections during balance checks, transfers, and counter updates
   - **Pattern**: Lock → Check funds → Transfer → Update counters → Unlock
   - **Prevents**: Race conditions on account balances and data corruption

2. **Output Synchronization (`g_output_mutex`)**
   - **Purpose**: Ensures atomic console output operations
   - **Scope**: All printf statements that span multiple lines or related data
   - **Pattern**: Lock → Print complete message → Unlock
   - **Prevents**: Interleaved output and garbled console messages

3. **Program State Coordination (Global Flags)**
   - **Mechanism**: Volatile boolean flags (`g_deadline_reached`, `g_insufficient_funds`)
   - **Purpose**: Thread-safe termination signaling without mutex overhead
   - **Access Pattern**: Write-once by detecting thread, read-many by all threads
   - **Atomicity**: Simple boolean operations are atomic on modern architectures

#### **Transfer Operation Flow**
```
Thread N Transfer Cycle:
1. Sleep for transfer period
2. Lock account_mutex
3. Check source account balance ≥ transfer amount
4. If sufficient: Perform transfer, update balances, increment counter
5. If insufficient: Set g_insufficient_funds flag
6. Unlock account_mutex
7. Lock output_mutex (if transfer occurred)
8. Print transfer details
9. Unlock output_mutex
10. Check termination conditions (deadline/insufficient funds)
```

#### **Deadlock Prevention**
- **Consistent Lock Ordering**: Always acquire account_mutex before output_mutex
- **Minimal Lock Duration**: Mutexes held only during critical operations
- **No Nested Locking**: Each mutex is acquired and released in single scope
- **Timeout Avoidance**: No blocking operations within critical sections

#### **Thread Coordination Strategy**
- **Cooperative Termination**: Threads check global flags after each transfer cycle
- **Priority Handling**: Insufficient funds takes precedence over deadline expiry
- **Graceful Shutdown**: All threads complete current transfer before terminating
- **Resource Cleanup**: Main thread waits for worker threads before mutex destruction

### Modular Architecture

**Input Processing Module** (`input_processing.h/.c`):
- `input_processing_read_double()`: Safely reads and validates positive double values
- `input_processing_read_int()`: Safely reads and validates positive integer values  

**Main Program** (`main.c`):
- Threading logic with POSIX threads (pthreads)
- Account management and transfer operations
- Synchronization using mutexes
- Termination condition handling

### Thread Safety Implementation

- **Account Mutex** (`g_account_mutex`): Protects shared account data during transfers
- **Output Mutex** (`g_output_mutex`): Ensures thread-safe console output
- **Program State**: Global flags for coordinated thread termination
- **Cleanup**: Proper mutex destruction on program exit

### Input Validation Security

- **Buffer Overflow Protection**: Uses `fgets()` instead of `scanf()`
- **Robust Parsing**: Uses `strtod()`/`strtol()` for safe numeric conversion
- **Range Validation**: Checks for reasonable value ranges (max 1 trillion)
- **Retry Limits**: Prevents infinite loops from malicious input (5 attempts max)

## Build System Details

### CMake Configuration
- Supports MinGW-w64 on Windows
- Automatic pthread detection and linking
- Debug and Release configurations
- Optional Doxygen documentation generation

### Makefile Features  
- Windows-compatible commands
- Debug build target with symbols
- Install/uninstall targets
- Code formatting with clang-format

## Troubleshooting

### Environment Issues
1. **"'gcc' is not recognized"** or **"'cmake' is not recognized"**:
   - **Quick Fix**: Run `$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"` in PowerShell
   - **Permanent Fix**: Add `C:\msys64\mingw64\bin` to your Windows PATH environment variable
   - **Verify**: Run `gcc --version` and `cmake --version`

2. **MSYS2 not installed**:
   - Download from: https://www.msys2.org/
   - Install to default location: `C:\msys64`
   - After installation, install build tools:
     ```bash
     pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-make
     ```

### Common Build Issues
1. **"pthread.h not found"**: Install MSYS2/MinGW-w64 and use GCC compiler
2. **CMake using wrong compiler**: Specify GCC explicitly: `-DCMAKE_C_COMPILER=gcc`
3. **Make commands not working**: Use `mingw32-make` instead of `make` on Windows

### Runtime Issues
4. **Program doesn't run**: Make sure to build with pthread support (`-lpthread` flag)
5. **Input validation fails**: Check that input values are within expected ranges
6. **Threads not working**: Verify pthread library is properly linked


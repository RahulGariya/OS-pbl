# Your Parallel Encryption and Decryption

## Overview

This project demonstrates the implementation of encryption and decryption mechanisms using parallel processing techniques in C++. By leveraging both multiprocessing and multithreading, the project aims to enhance the efficiency and performance of cryptographic operations.

## Branches

The repository contains two primary branches, each focusing on a distinct parallel processing approach:

### 1. `add/childProcessing`

**Description:** This branch showcases the use of parallel multiprocessing by creating child processes to handle encryption and decryption tasks. It utilizes the `fork()` system call to spawn child processes, enabling concurrent execution of tasks.

**Key Features:**

- **Process Management:** Implements process creation and management using `fork()` (Unix) or `CreateProcess()` (Windows).
- **Task Queue:** Manages encryption and decryption tasks using a queue structure.
- **Task Execution:** Child processes execute tasks independently, allowing parallel processing.

### 2. `add/multithreading`

**Description:** This branch focuses on multithreading combined with shared memory to perform encryption and decryption. It employs POSIX threads (`pthread`) and utilizes shared memory segments for efficient inter-thread communication.

**Key Features:**

- **Multithreading:** Implements concurrent execution using POSIX threads.
- **Shared Memory:** Utilizes shared memory for communication between threads.
- **Semaphores:** Employs semaphores to manage synchronization and ensure data consistency.

## Building the Project

### Prerequisites

- **C++17 compatible compiler** (GCC, Clang, or MSVC)
- **CMake** (version 3.16 or higher)
- **Make** (for Unix/Linux systems)

### Windows Build Instructions

#### Option 1: Using CMake (Recommended)

1. **Install Prerequisites:**
   - Install [Visual Studio Community](https://visualstudio.microsoft.com/vs/community/) or [Visual Studio Build Tools](https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio-2022)
   - Install [CMake](https://cmake.org/download/)

2. **Build using PowerShell:**
   ```powershell
   # Open Developer PowerShell for VS 2022
   .\build_windows.ps1
   ```

3. **Build using Command Prompt:**
   ```cmd
   # Open Developer Command Prompt for VS 2022
   build_windows.bat
   ```

4. **Manual CMake build:**
   ```cmd
   mkdir build
   cd build
   cmake .. -G "Visual Studio 17 2022" -A x64
   cmake --build . --config Release
   ```

#### Option 2: Using Make (if available)

```cmd
make
```

### Unix/Linux Build Instructions

1. **Install Prerequisites:**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install build-essential cmake
   
   # CentOS/RHEL
   sudo yum install gcc-c++ cmake make
   ```

2. **Build using CMake:**
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

3. **Build using Make:**
   ```bash
   make
   ```

## Running the Application

### Windows
```cmd
# Navigate to the build directory
cd build\bin\Release

# Run the main application
encrypt_decrypt.exe

# Or run the cryption utility directly
cryption.exe "path\to\file.txt,ENCRYPT"
```

### Unix/Linux
```bash
# Navigate to the build directory
cd build/bin

# Run the main application
./encrypt_decrypt

# Or run the cryption utility directly
./cryption "path/to/file.txt,ENCRYPT"
```

## Usage

1. **Run the main application:**
   ```bash
   ./encrypt_decrypt  # or encrypt_decrypt.exe on Windows
   ```

2. **Enter directory path when prompted:**
   ```
   Enter the directory path: test
   ```

3. **Enter action when prompted:**
   ```
   Enter the action (encrypt/decrypt): encrypt
   ```

The application will recursively process all files in the specified directory, encrypting or decrypting them based on your choice.

## Project Structure

```
encrypty/
├── main.cpp                          # Main application entry point
├── CMakeLists.txt                    # CMake build configuration
├── Makefile                          # Traditional Make build file
├── build_windows.bat                 # Windows batch build script
├── build_windows.ps1                 # Windows PowerShell build script
├── src/
│   └── app/
│       ├── encryptDecrypt/
│       │   ├── Cryption.cpp          # Encryption/decryption implementation
│       │   ├── Cryption.hpp          # Encryption/decryption header
│       │   └── CryptionMain.cpp      # Standalone cryption utility
│       ├── fileHandling/
│       │   ├── IO.cpp                # File I/O operations
│       │   ├── IO.hpp                # File I/O header
│       │   └── ReadEnv.cpp           # Environment file reading
│       └── processes/
│           ├── ProcessManagement.cpp  # Cross-platform process management
│           ├── ProcessManagement.hpp # Process management header
│           └── Task.hpp              # Task definition
└── test/                             # Test files directory
    ├── test1.txt
    └── test2.txt
```

## Cross-Platform Compatibility

This project is designed to work on both Windows and Unix-like systems:

- **Windows:** Uses `CreateProcess()` API for process management
- **Unix/Linux:** Uses `fork()` and `exec()` system calls
- **Path Handling:** Uses `std::filesystem` for cross-platform path operations
- **Build System:** Supports both CMake and traditional Make

## Troubleshooting

### Windows Issues

1. **"CMake is not installed" error:**
   - Download and install CMake from https://cmake.org/download/
   - Make sure CMake is added to your system PATH

2. **"Visual Studio Build Tools not found" error:**
   - Install Visual Studio Community or Build Tools
   - Run the build script from Developer Command Prompt or Developer PowerShell

3. **"cryption.exe not found" error:**
   - Make sure both executables are built successfully
   - Check that `cryption.exe` is in the same directory as `encrypt_decrypt.exe`

### Unix/Linux Issues

1. **Missing pthread library:**
   ```bash
   sudo apt-get install libpthread-stubs0-dev  # Ubuntu/Debian
   ```

2. **Permission denied:**
   ```bash
   chmod +x encrypt_decrypt cryption
   ```


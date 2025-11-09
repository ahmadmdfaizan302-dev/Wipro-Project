# Simple File Explorer

A basic file explorer application written in C++ for Wipro placement preparation. This project demonstrates fundamental programming concepts including input/output operations, file system manipulation, error handling, and control structures.

## Features

- List files in the current directory
- Create new directories
- Delete files
- Display file information
- Simple menu-driven interface

## Prerequisites

To compile and run this program, you need:

1. Windows Subsystem for Linux (WSL) with a Linux distribution installed
2. G++ compiler (installed in WSL)

### Method 1: Running from PowerShell

1. Check if WSL is installed:
   ```powershell
   wsl --version
   ```
   If not installed, open PowerShell as Administrator and run:
   ```powershell
   wsl --install
   ```

2. After WSL is installed, compile the program:
   ```powershell
   wsl g++ -std=c++17 main.cpp -o file_explorer
   ```

3. Run the program:
   ```powershell
   wsl ./file_explorer
   ```

### Method 2: Running directly in WSL (Recommended)

1. Open WSL terminal (Windows Terminal or type 'wsl' in PowerShell)

2. Install required compiler (first time only):
   ```bash
   sudo apt update
   sudo apt install build-essential
   ```

3. Navigate to the project directory:
   ```bash
   cd /mnt/d/assignment\ 1
   ```

4. Compile the program:
   ```bash
   g++ -std=c++17 main.cpp -o file_explorer
   ```

5. Run the program:
   ```bash
   ./file_explorer
   ```

## How to Use the Program

When you run the program, you'll see this menu:
```
=== Simple File Explorer ===
1. List files in current directory
2. Create a new directory
3. Delete a file
4. Display file information
5. Exit
Enter your choice (1-5):
```

### Option 1: List Files
- Type `1` and press Enter
- Shows all files and directories with their types and sizes
- Directories will show size as 0

### Option 2: Create Directory
- Type `2` and press Enter
- Enter the name for your new directory
- Example: `my_folder`

### Option 3: Delete File
- Type `3` and press Enter
- Enter the name of the file to delete
- Example: `test.txt`
- Be careful: deletion is permanent!

### Option 4: File Information
- Type `4` and press Enter
- Enter the file name to inspect
- Shows name, size, and type

### Option 5: Exit
- Type `5` to close the program

Example Output:
```
=== Simple File Explorer ===
1. List files in current directory
2. Create a new directory
3. Delete a file
4. Display file information
5. Exit
Enter your choice (1-5): 1

Files in current directory:
Name                           Type      Size(B)   
--------------------------------------------------
main.cpp                      File      3701
file_explorer                 File      54656
README.md                     File      2782
my_folder                     Dir       0
```

## Code Structure

The program is organized into several functions:

- `displayMenu()`: Shows the main menu options
- `listFiles()`: Lists all files in the current directory
- `createDirectory()`: Creates a new directory
- `deleteFile()`: Deletes a specified file
- `displayFileInfo()`: Shows information about a specified file
- `main()`: Contains the main program loop and menu handling

## Learning Points

This project demonstrates several important C++ concepts:

1. File System Operations using `std::filesystem`
2. Error Handling with try-catch blocks
3. Input/Output Operations
4. Control Structures (loops, switch statements)
5. String Manipulation
6. Formatted Output

## Notes for Interviewers

This project showcases:
- Understanding of basic C++ syntax and features
- File system manipulation capabilities
- Error handling practices
- User input validation
- Clean code organization and documentation
- Use of modern C++ features (C++17 filesystem)
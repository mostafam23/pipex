# Pipex

A 42 School project that recreates the behavior of Unix shell pipelines in C, simulating the functionality of the pipe operator (`|`) in bash.

## 📋 Table of Contents

- [About](#about)
- [Features](#features)
- [Installation](#installation)
- [Usage](#usage)
- [Examples](#examples)
- [Project Structure](#project-structure)
- [Technical Details](#technical-details)
- [Testing](#testing)
- [Author](#author)

## 🎯 About

Pipex is a system programming project that implements the core functionality of Unix pipelines. The program takes four parameters and executes two commands in a pipeline, redirecting input from a file and output to another file, mimicking the shell command:

```bash
< file1 cmd1 | cmd2 > file2
```

This project demonstrates understanding of:
- Process creation and management
- Inter-process communication (IPC)
- File descriptor manipulation
- Unix system calls
- Memory management

## ✨ Features

- **Pipeline Simulation**: Executes two commands connected by a pipe
- **File Redirection**: Handles input/output file redirection
- **Error Handling**: Comprehensive error management for all edge cases
- **Memory Safety**: No memory leaks, follows 42 Norm standards
- **System Calls**: Uses fork(), pipe(), execve(), dup2(), and other Unix system calls

## 🚀 Installation

1. Clone the repository:
```bash
git clone https://github.com/yourusername/pipex.git
cd pipex
```

2. Compile the project:
```bash
make
```

3. Clean object files (optional):
```bash
make clean    # Remove object files
make fclean   # Remove object files and executable
make re       # Rebuild everything
```

## 💡 Usage

```bash
./pipex file1 cmd1 cmd2 file2
```

### Parameters:
- `file1`: Input file to read from
- `cmd1`: First command to execute
- `cmd2`: Second command to execute
- `file2`: Output file to write to

The program replicates the behavior of:
```bash
< file1 cmd1 | cmd2 > file2
```

## 📝 Examples

### Basic Usage:
```bash
./pipex infile "ls -l" "wc -l" outfile
```
Equivalent to: `< infile ls -l | wc -l > outfile`

### With Text Processing:
```bash
./pipex input.txt "grep hello" "sort" output.txt
```
Equivalent to: `< input.txt grep hello | sort > output.txt`

### Using Cat and Grep:
```bash
./pipex file.txt "cat" "grep pattern" result.txt
```
Equivalent to: `< file.txt cat | grep pattern > result.txt`

## 📁 Project Structure

```
pipex/
├── src/
│   ├── pipex.c          # Main program logic
│   ├── utils.c          # Utility functions
│   ├── error_handling.c # Error management
│   └── path_finding.c   # Command path resolution
├── include/
│   └── pipex.h         # Header file with prototypes
├── Makefile            # Build configuration
└── README.md           # This file
```

## 🔧 Technical Details

### System Calls Used:
- `fork()` - Create child processes
- `pipe()` - Create communication channel between processes
- `execve()` - Execute commands
- `dup2()` - Duplicate file descriptors
- `open()` - Open files
- `close()` - Close file descriptors
- `wait()`/`waitpid()` - Wait for child processes

### Process Flow:
1. Create a pipe for inter-process communication
2. Fork first child process for `cmd1`
3. Fork second child process for `cmd2`
4. Set up file descriptors and redirections
5. Execute commands using `execve()`
6. Parent process waits for children to complete

### Error Handling:
- Invalid number of arguments
- File permission errors
- Command not found
- Pipe creation failures
- Fork failures
- Memory allocation errors

## 🧪 Testing

Test your pipex implementation against the shell equivalent:

```bash
# Test 1: Basic functionality
./pipex infile "ls -l" "wc -l" outfile
< infile ls -l | wc -l > expected

# Test 2: Compare outputs
diff outfile expected

# Test 3: Error cases
./pipex nonexistent "ls" "wc" outfile
./pipex infile "invalidcmd" "wc" outfile
```

## 📚 Learning Outcomes

This project teaches:
- Unix process management and lifecycle
- Inter-process communication mechanisms
- File descriptor manipulation
- System programming best practices
- Memory management in C
- Error handling in system calls

## 🛠️ Built With

- **C** - Programming language
- **Unix System Calls** - Core functionality
- **GCC** - Compiler
- **Make** - Build automation

## 📖 Resources

- [Unix System Calls Manual](https://man7.org/linux/man-pages/)
- [42 Norm Guidelines](https://github.com/42School/norminette)
- [Advanced Programming in the Unix Environment](https://www.apue.com/)

## 👤 Author

**Your Name**
- GitHub: [@mostafam23](https://github.com/mostafam23)
- 42 Intra: `mel-moha`

## 📄 License

This project is part of the 42 School curriculum. Please respect the school's academic integrity policies.

---

*This project was completed as part of the 42 School curriculum. The goal is to understand Unix system programming and process management through hands-on implementation.*
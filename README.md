# Command Line Todo App

A simple command-line todo application built in C. This app allows you to manage your tasks from the terminal, including adding, listing, deleting, and marking tasks as completed.

## Features

- **Add a new task**: Add a task to your todo list.
- **List all tasks**: View all tasks in the todo list.
- **Mark a task as completed**: Mark a task as completed with a simple command.
- **Delete a task**: Remove a task from the list.
- **Persistent data**: Tasks are saved to a file (`todo.txt`) so they persist between program runs.

## Requirements

- C Compiler (e.g., GCC)
- Linux, macOS, or Windows with a terminal/command prompt

## Installation

### Step 1: Clone the Repository

Clone the repository to your local machine:

```bash
git clone https://github.com/yourusername/command_line_todo.git
cd command_line_todo
```

### Step 2: Compile the Program

Make sure you have a C compiler (e.g., GCC) installed. Run the following command to compile the program:

```bash
gcc -o command_line_todo main.c todo.c
```

### Step 3: Run the Program

After compiling, you can run the application using:

```bash
./command_line_todo
```

## Usage

### Command Options

When you run the program, you'll be presented with a simple menu with options to manage your todo list:

1. **Add a new task**: Enter a description for the new task.
2. **List all tasks**: Display all tasks currently in your todo list.
3. **Mark a task as completed**: Provide the task ID to mark a task as completed (e.g., `[X] Task description`).
4. **Delete a task**: Provide the task ID to delete the task from the list.
5. **Exit**: Quit the application.

### Example Workflow

1. **Add tasks**:

   - Select the option to add a new task and enter the task description.
   - Example: "Buy groceries"

2. **List tasks**:

   - Select the option to list all tasks, and the program will display the current todo list, with an ID for each task.

3. **Mark a task as completed**:

   - Choose the option to mark a task as completed by providing its task ID. For example:

     ```text
     Task 2 marked as completed: [X] Buy groceries
     ```

4. **Delete a task**:

   - Choose the option to delete a task and provide the task ID.

5. **Exit**:

   - Choose the option to exit the program.

## File Structure

The project contains the following files:

```
command_line_todo/
    ├── todo.txt          # Persistent file where tasks are stored
    ├── main.c            # Main entry point of the application
    ├── todo.c            # Code to handle tasks (add, list, delete, mark complete)
    └── todo.h            # Header file for task-related functions
```

- **`todo.txt`**: This is where all your tasks are stored. Tasks are appended to the file when added, and completed/deleted tasks are updated accordingly.
- **`main.c`**: The main program logic which handles user input and calls the relevant functions from `todo.c`.
- **`todo.c`**: Contains the logic for reading, writing, listing, and manipulating tasks.
- **`todo.h`**: Header file for declaring task management functions.

## Example Screenshot

```
Welcome to the Command Line Todo App!

Please choose an option:
1. Add a new task
2. List all tasks
3. Mark a task as completed
4. Delete a task
5. Exit

> 2

Current Tasks:
1. [ ] Buy groceries
2. [ ] Call John
3. [ ] Finish homework

> 1

Enter task description:
> Buy groceries

Task added: "Buy groceries"

> 2

Current Tasks:
1. [ ] Buy groceries
2. [ ] Call John
3. [ ] Finish homework

> 3

Enter task ID to mark as completed:
> 1

Task 1 marked as completed: [X] Buy groceries

> 2

Current Tasks:
1. [X] Buy groceries
2. [ ] Call John
3. [ ] Finish homework

> 5
Exiting...
```

## Notes

- Tasks are stored in `todo.txt` in the format:

  - `[ ] Task description` for incomplete tasks
  - `[X] Task description` for completed tasks

- Ensure that the `todo.txt` file is writable and accessible to avoid errors when saving tasks.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Contributions

Feel free to fork this repository, make improvements, and submit pull requests. Contributions are always welcome!

### Install GCC

For Ubuntu:

```bash
sudo apt install gcc -y
```

## Compile using gcc

```bash
gcc -g -Wall -Wextra -o cmd_todo.out cmd_todo.c
```

## Execute the object file

1. Simple execute

```bash
./cmd_todo.out
```

## For Windows:

**NOTE** Clang will throw error for fopen is deprecated

### Install clang

1. Install Microsoft Visual Studio
2. Add to your windows path:
3. Win+ R > sysdm.cpl
4. Advanced > Environment Variables
5. System variables > Path > Edit
6. Add (C:\Program Files\Microsoft Visual Studio\18\<Version>\VC\Tools\Llvm\bin
   )

### Compile using clang

```bash
clang -c cmd_todo.c -o cmd_todo.o
clang cmd_todo.o -o cmd_todo_x64.exe
```

### Execute the object file

1. Simple execute

```bash
cmd_todo_x64.exe
```

## Creating tag

```bash
# 1. Check existing tags
git tag
# 2. Create a valid tag
git tag -a v1.0.0 -m "Release version 1.0.0"
# or lightweight tag
git tag v1.0.0
# push tag to remote
git push origin v1.0.0
```

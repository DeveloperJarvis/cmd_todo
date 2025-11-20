#include <stdio.h>
#include <string.h>

#define PRINT_WELCOME printf("Welcome to the Command Line TODO App\n");

// Safe fopen macro for MVSC compatibilty
#if defined(_MSC_VER)
#define FOPEN(fptr, filename, mode)          \
	if (fopen_s(&fptr, filename, mode) != 0) \
	{                                        \
		perror("Error opening file");        \
	}
#define SCAN scanf_s
#define STRCAT(string1, string2) strcat_s(string1, sizeof(string1), string2)
#else
#define FOPEN(fptr, filename, mode) \
	(fptr = fopen(filename, mode))
#define SCAN scanf
#define STRCAT(string1, string2) strcat(string1, string2)
#endif

void print_help()
{
	printf(" -h --help	List all options\n");
	printf(" -s --silent	Skip printing option menu\n");
	printf(" -v --version	print version details\n\n");
}

void print_version(char *name)
{
	printf("%s 1.0.0\n\n", name);
}

void print_option_menu()
{

	printf("Please choose an option:\n");
	printf("1. Add a new task\n");
	printf("2. List all tasks\n");
	printf("3. Mark a task as completed\n");
	printf("4. Delete a task\n");
	printf("5. Exit\n\n");
}

// Forward declarations for task functions
void add_task(char *filename);
void list_all_tasks(char *filename);
void mark_task_as_completed(char *filename);
void delete_task(char *filename);

void todo_task(char *filename)
{
	int c;
	while (1)
	{
		printf("Choose an option (0 for listing menu options again): ");
		if (SCAN("%d", &c) != 1)
		{
			while (getchar() != '\n')
				; // clear buffer
			printf("Invalid input. Please enter a number.\n");
			continue;
		}
		switch (c)
		{
		case 0:
		{
			print_option_menu();
			break;
		}
		case 1:
		{
			add_task(filename);
			break;
		}
		case 2:
		{
			list_all_tasks(filename);
			break;
		}
		case 3:
		{
			mark_task_as_completed(filename);
			break;
		}
		case 4:
		{
			delete_task(filename);
			break;
		}
		case 5:
			return; // Exit loop
		default:
		{
			printf("Invalid entry \n");
			print_option_menu();
		}
		}
	}
}

int check_task_exist_by_id(char *filename, int task_id)
{
	FILE *fptr;
	char line[128];
	int current_id = 1; // Task IDs starts from 1

	FOPEN(fptr, filename, "r"); // fopen => r: read mode
	if (fptr == NULL)
		return -1; // file not found

	while (fgets(line, sizeof(line), fptr))
	{
		if (current_id == task_id)
		{
			fclose(fptr);
			return 1; // Task exists
		}
		current_id++;
	}

	if (fptr != NULL)
	{
		fclose(fptr);
	}
	return 0; // Task does not exist
}

int check_task_exist_by_text(char *filename, char *line)
{
	FILE *fptr;
	char current_line[128];

	FOPEN(fptr, filename, "r"); // fopen => r: read mode
	if (fptr == NULL)
		return -1; // file not found

	while (fgets(current_line, sizeof(current_line), fptr))
	{
		current_line[strcspn(current_line, "\n")] = 0;
		line[strcspn(line, "\n")] = 0;
		if (strcmp(line, current_line) == 0) // compare by ignoring prefix
		{
			if (fptr != NULL)
			{
				fclose(fptr);
			}
			return 1; // Task exists
		}
	}

	if (fptr != NULL)
	{
		fclose(fptr);
	}
	return 0; // Task does not exist
}

void append_task(char *filename, char *line)
{
	FILE *fptr;
	FOPEN(fptr, filename, "a"); // fopen => a: append mode
	if (fptr == NULL)
	{
		printf("Error opening file: %s\n", filename);
		return;
	}
	fprintf(fptr, "[ ] %s\n", line); // Append task as not completed
	if (fptr != NULL)
	{
		fclose(fptr);
	}
}

// This task takes input of task to be added
void add_task(char *filename)
{
	char line[128];
	int task_exist = 0;

	// Clear input buffer before taking user input
	getchar(); // to clear any lingering '\n' from previous input

	printf("Enter task description: (Max 120 characters)\n");
	printf("> ");
	fgets(line, sizeof(line), stdin);

	// check if the task already exists
	task_exist = check_task_exist_by_text(filename, line);

	if (!task_exist)
	{
		// Task does not exist, add it
		append_task(filename, line);
	}
	else if (task_exist)
	{
		// Task exists, notify the user
		printf("Task already in todo list\n");
	}

	return; // Exit the function and return to the menu
}

// Get all task from file and print them
void list_all_tasks(char *filename)
{
	printf("Current Tasks:\n");
	int list_count = 1;
	char line[128];
	FILE *fptr;

	FOPEN(fptr, filename, "r");
	if (fptr == NULL)
	{
		printf("Error opening file");
		return;
	}

	while (fgets(line, sizeof(line), fptr))
	{
		printf("%d. %s", list_count, line);
		list_count++;
	}

	if (fptr != NULL)
	{
		fclose(fptr);
	}
}

int task_status_for_marking_completed(char *filename, int task_id)
{
	// check_task_exist_by_id
	int check_response = check_task_exist_by_id(filename, task_id);
	// return -1 for taskid does not exit
	if (!check_response)
		return -1;
	// if exist
	else if (check_response)
	{
		int current_id = 1; // Task starts from 1
		char line[128];
		FILE *fptr;

		FOPEN(fptr, filename, "r"); // fopen => r: read mode
		if (fptr == NULL)
		{
			printf("Error opening file: %s\n", filename);
			return -2; //
		}

		while (fgets(line, sizeof(line), fptr))
		{
			if (current_id == task_id)
			{
				line[strcspn(line, "\n")] = 0;
				// Look for the "[ ]" pattern (incomplete task)
				if (strstr(line, "[ ]") != NULL)
					return 1; // Task is incomplete and can be marked completed
				// Look for the "[X]" pattern (completed task)
				else if (strstr(line, "[X]") != NULL)
					return 0; // Task already completed
			}
			current_id++;
		}
		if (fptr != NULL)
		{
			fclose(fptr);
		}
	}

	return -2; // unexpected error
}

void mark_task_completed(char *filename, int task_id)
{
	// mark task completed [X]
	int current_id = 1; // Task starts from 1
	char line[128];
	FILE *fptr, *temp_fptr;

	FOPEN(fptr, filename, "r"); // fopen => r: read mode
	if (fptr == NULL)
	{
		printf("Error opening file: %s\n", filename);
		return;
	}

	FOPEN(temp_fptr, "temp.txt", "w"); // fopen => w: write mode
	if (temp_fptr == NULL)
	{
		printf("Error creating temporary file.\n");
		if (fptr != NULL)
		{
			fclose(fptr);
		}
		return;
	}

	int task_found = 0;
	while (fgets(line, sizeof(line), fptr))
	{
		if (current_id == task_id)
		{
			line[strcspn(line, "\n")] = 0;
			// Mark task as completed by replacing "[ ]" with "[X]"
			if (strstr(line, "[ ]") != NULL)
			{
				line[1] = 'X'; // Replace "[ ]" with "[X]"
				task_found = 1;
			}
			STRCAT(line, "\n");
		}
		fputs(line, temp_fptr); // remaining entries as it is
		current_id++;
	}

	if (!task_found)
	{
		printf("Task ID %d not found.\n", task_id);
		remove("temp.txt");
		if (temp_fptr != NULL)
		{
			fclose(temp_fptr);
		}
		if (fptr != NULL)
		{
			fclose(fptr);
		}
		return;
	}

	if (temp_fptr != NULL)
	{
		fclose(temp_fptr);
	}
	if (fptr != NULL)
	{
		fclose(fptr);
	}

	// man remove:	#include <stdio.h>
	// 		int remove(const char *pathname);
	remove(filename); // Remove original file
	// man rename: #include <stdio.h>
	//	       int rename(const char *oldpath, const char *newpath);
	if (rename("temp.txt", filename) != 0)
		perror("rename"); // Rename temporary file to original
}

void mark_task_as_completed(char *filename)
{
	int task_id;
	int check = -2;
	printf("Enter Task ID to mark as completed:\n");
	printf("> ");
	if (SCAN("%d", &task_id) != 1)
	{
		while (getchar() != '\n')
			; // clear buffer
		printf("Invalid input. Please enter a valid Task ID.\n");
		return;
	}

	check = task_status_for_marking_completed(filename, task_id);
	if (check == 0)
		printf("Task already marked as completed\n");
	else if (check == 1)
		mark_task_completed(filename, task_id);
	else if (check == -1)
		printf("Task ID does not exist.\n");
	else if (check == -2)
		printf("Error opening file: %s\n", filename);
}

void delete_task_by_id(char *filename, int task_id)
{
	FILE *fptr, *temp_fptr;
	char line[128];
	int current_id = 1; // task id starts from 1

	FOPEN(fptr, filename, "r"); // fopen => r: read mode
	if (fptr == NULL)
	{
		printf("Error opening file: %s\n", filename);
		return;
	}

	FOPEN(temp_fptr, "temp.txt", "w"); // fopen => w: write mode
	if (temp_fptr == NULL)
	{
		printf("Error creating temporary file.\n");
		if (fptr != NULL)
		{
			fclose(fptr);
		}
		return;
	}

	while (fgets(line, sizeof(line), fptr))
	{
		if (current_id != task_id)
		{
			fputs(line, temp_fptr);
		}
		current_id++;
	}

	if (temp_fptr != NULL)
	{
		fclose(temp_fptr);
	}
	if (fptr != NULL)
	{
		fclose(fptr);
	}

	// man remove:	#include <stdio.h>
	// 		int remove(const char *pathname);
	remove(filename); // Remove original file
	// man rename: #include <stdio.h>
	//	       int rename(const char *oldpath, const char *newpath);
	if (rename("temp.txt", filename) != 0)
		perror("rename"); // Rename temporary file to original
}

void delete_task(char *filename)
{
	int task_id;
	printf("Enter task id to delete:\n");
	printf("> ");
	if (SCAN("%d", &task_id) != 1)
	{
		while (getchar() != '\n')
			; // clear buffer
		printf("Invalid task ID input.\n");
		return;
	}
	if (check_task_exist_by_id(filename, task_id) == 1)
	{
		delete_task_by_id(filename, task_id);
	}
	else
	{
		printf("Task ID does not exist\n");
	}
}

int main(int argc, char *argv[])
{
	int skip = 0;
	char *default_filename = "todo.txt";
	if (argc > 1)
	{
		if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
		{
			print_help();
			return 0;
		}
		else if (strcmp(argv[1], "-s") == 0 || strcmp(argv[1], "--silent") == 0)
		{
			skip = 1;
		}
		else if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0)
		{
			char *name = argv[0];
			print_version(name);
			return 0;
		}
		else
		{
			printf("Option not supported\n");
			return 1;
		}
	}
	PRINT_WELCOME;
	if (!skip)
		print_option_menu();

	todo_task(default_filename);

	return 0;
}

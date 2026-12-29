
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <string.h>

void list_directory(const char *path)
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir(path);

    if (dir == NULL)
    {
        perror("opendir");
        return;
    }

    printf("\nDirectory contents:\n");

    while ((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);
}

int main()
{
    pid_t pid;
    int status;
    int fd;
    struct stat file_info;

    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0)
    {
        printf("Child Process ID: %d\n", getpid());

        printf("Child lists directory contents:\n");

        execlp("ls", "ls", "-l", NULL);

        perror("exec failed");
        exit(1);
    }
    else
    {
        printf("Parent Process ID: %d\n", getpid());

        wait(&status);

        printf("\nChild process completed.\n");

        if (WIFEXITED(status))
            printf("Exit status: %d\n", WEXITSTATUS(status));

        fd = open("testfile.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

        if (fd < 0)
        {
            perror("File open failed");
            exit(1);
        }

        write(fd, "Hello, this is a test file!", 27);

        close(fd);

        printf("\nFile created successfully.\n");

        if (stat("testfile.txt", &file_info) == 0)
        {
            printf("File exists.\n");
            printf("File size: %ld bytes\n",
                   (long)file_info.st_size);

            printf("File permissions: %o\n",
                   file_info.st_mode & 0777);
        }
        else
        {
            perror("stat failed");
        }

        list_directory(".");

        printf("\nParent process completed.\n");
    }

    return 0;
}

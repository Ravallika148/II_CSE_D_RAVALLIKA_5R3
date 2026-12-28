
#include <stdio.h>
int main(int argc, char *argv[])
{
    FILE *src, *dest;
    char ch;
    if (argc != 3)
    {
        printf("Usage: ./cp source destination");
        return 1;
    }

    src = fopen(argv[1], "r");
    dest = fopen(argv[2], "w");

    if (src == NULL || dest == NULL)
    {
        printf("File opening failed");
        return 1;
    }
    while ((ch = fgetc(src)) != EOF)
    {
        fputc(ch, dest);
    }
    printf("File copied successfully");
    fclose(src);
    fclose(dest);

    return 0;
}


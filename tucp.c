// Nene Coulibaly

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>

void copy_file(const char *source, const char *destination);
int is_directory(const char *path);

int main(int argc, char *argv[])
{
    if (argc < 3) // Parse / check command line arguments
    {
        fprintf(stderr, "Error: Arguments\n");
        exit(EXIT_FAILURE);
    }

    const char *destination = argv[argc - 1];

    if (is_directory(destination))
    {
        // Destination is a directory
        // Copy files to directory
        for (int i = 1; i < argc - 1; i++)
        {
            char dest_file[256];
            snprintf(dest_file, sizeof(dest_file), "%s/%s", destination, strrchr(argv[i], '/') ? strrchr(argv[i], '/') + 1 : argv[i]);
            copy_file(argv[i], dest_file);
            printf("File copied successfully from %s to %s\n", argv[i], dest_file);
        }
    }
    else
    {
        // Destination is a file
        if (argc != 3)
        {
            fprintf(stderr, "Error: Copying to destination file must include 2 arguments \n");
            exit(EXIT_FAILURE);
        }

        // Copy source file to destination file
        copy_file(argv[1], destination);
        printf("File copied successfully from %s to %s\n", argv[1], destination);
    }

    return 0;
}

int is_directory(const char *path)
{
    struct stat path_stat;

    // Check if path is directory
    if (stat(path, &path_stat) == 0)
    {
        return S_ISDIR(path_stat.st_mode);
    }
    return 0;
}

void copy_file(const char *source, const char *destination)
{
    FILE *src = fopen(source, "rb"); // Open source in read binary
    if (!src)
    {
        perror("Error opening source file");
        exit(EXIT_FAILURE);
    }

    FILE *dest = fopen(destination, "wb"); // Open destination in write binary
    if (!dest)
    {
        perror("Error opening destination file");
        fclose(src);
        exit(EXIT_FAILURE);
    }

    char buffer[4096]; // Temp data storage
    size_t bytesRead;

    // Read from source and write to dest using buffer
    while ((bytesRead = fread(buffer, 1, sizeof(buffer), src)) > 0)
    {
        fwrite(buffer, 1, bytesRead, dest);
    }

    fclose(src);
    fclose(dest);
}

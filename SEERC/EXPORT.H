/* Common for both SeeRC and WSeeRC */
void exportSeeRCSymbols()
{
        scAdd_Internal_Header("stdio",

        "typedef int FILE;\n"

        "import int printf(char *,...);\n"
        "import int sprintf(char*,char *,...);\n"
        "import int scanf(char *,...);\n"
        "import int getchar();\n"
        "import int scrandom(int);\n"
        "import int rand();\n"
        "import int srand(int seed);\n"
        "import int strcpy(char *,char *);\n"
        "import int strcmp(char *,char *);\n"
        "import int strtol(char *,char **,int);\n"
        "import int atoi(char *);\n"
        "import double atof(char *);\n"
        "import unsigned int strtoul(char *,char **,int);\n"
        "import double strtod(char *,char **);\n"
        "import char *strdup(char *);\n"
        "import int strlen(char *);\n"
        "import double sqrt(double);\n"
        "import double sin(double);\n"
        "import double cos(double);\n"
        "import void* malloc(int);\n"
        "import void free(void *);\n"

        "import FILE *fopen(const char *name, const char *mode);\n"
        "import void fclose(FILE *f);\n"
        "import int fprintf(FILE *f,char *,...);\n"
        "import int fscanf(FILE *f,char *,...);\n"
        "import int feof(FILE *f);\n"
        "import int fgetc(FILE *file);\n"
        "import int fflush(FILE *file);\n"
        "import char *fgets(char *buffer,int maxlength,FILE *file);\n"
        "import int fputc(int character, FILE *file);\n"
        "import int fputs(const char *string,FILE *file);\n"
        "#define SEEK_SET 0\n"
        "#define SEEK_CUR 1\n"
        "#define SEEK_END 2\n"
        "import int fseek(FILE *file, int offset, int mode);\n"
//        "import FILE *stdin;\n"
//        "import FILE *stdout;\n"
//        "import FILE *stderr;\n"

        );
        scExport_Kernel();
}
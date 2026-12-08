#include <stdio.h>

int main(int argc, char **argv)
{
    (void)argv;
    if (argc == 1)
    {
        printf("%s\n", "On peut continuer");
        return (1);
    }
    else
    {
        printf("%s\n", "Pas le bon nombre");

    }
    return (0);
}

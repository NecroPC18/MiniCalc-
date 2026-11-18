#include <stdio.h>
#include <string.h>

int main(void)
{
    char name[] = "rami";
    int age = 18;
    float grade = 6.5;

    FILE *in = fopen("table.html", "r");
    if (in == NULL)
        return 1;

    FILE *out = fopen("table.tmp", "w");
    if (out == NULL) {
        fclose(in);
        return 1;
    }

    char line[1024];
    int inserted = 0;

    while (fgets(line, sizeof(line), in) != NULL) {
        if (!inserted && strstr(line, "</tbody>") != NULL) {
            fprintf(out,
                "<tr>"
                "<td>%s</td>"
                "<td>%d</td>"
                "<td>%f</td>"
                "</tr>\n",
                name, age, grade
            );
            inserted = 1;
        }
        fputs(line, out);
    }

    fclose(in);
    fclose(out);

    if (!inserted) {
        remove("table.tmp");
        return 1;
    }

    remove("table.html");
    rename("table.tmp", "table.html");
    return 0;
}
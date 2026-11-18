#include <stdio.h>
#include <string.h>

int main(void)
{
    char name[] = "rami";
    int age = 18;
    float grade = 6.5

    FILE *in = fopen("table.html", "r");  //here we open the file to chek if its empty set and we use pointer to put the text in file in the variable named in
    if (in == NULL){
        return 1;

    FILE *out = fopen("table.tmp", "w");  //here we open it as a writer
    if (out == NULL) {
        fclose(in);
        return 1;
    }

    char line[10000];
    int x = 0;

    while (fgets(line, sizeof(line), in) != NULL) {  //read lines of in till the end and put it in line var
        if (!x && strstr(line, "</tbody>") != NULL) {  //
            fprintf(out,
                "<tr>"
                "<td>%s</td>"
                "<td>%d</td>"
                "<td>%f</td>"
                "</tr>\n",
                name, age, grade
            );
            x = 1;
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

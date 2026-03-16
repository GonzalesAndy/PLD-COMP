/* écriture via pointeur sur char */
int main() {
    char c = 'A';
    char *p = &c;
    *p = *p + 2; /* devient 'C' */
    return c;
}


/* variable utilisee sans initialisation : comportement indetermine
   gcc initialise souvent a 0, notre compilateur peut donner n'importe quoi */
int main() {
    int x;
    return x;
}


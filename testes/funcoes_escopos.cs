class P {
    static int soma(int a, int b) { return a + b; }
    static void Main() {
        int r = soma(1);          // argumentos insuficientes
        int s = soma(1, 2, 3);    // argumento excedente
        if (r > 0) { int z = 1; }
        z = 3;                    // z fora do escopo
    }
}

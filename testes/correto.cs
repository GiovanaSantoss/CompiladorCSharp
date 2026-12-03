using System;
namespace Teste {
    class Program {
        static void Main(string[] args) {
            int idade = 19;
            int numero = 10;
            int resultado = idade + numero * 2;
            double media = resultado / 2.5;
            if (resultado > 20) Console.WriteLine(resultado);
            else Console.WriteLine("Menor");
            for (int i = 0; i < 3; i++) { resultado += i; }
            while (numero > 0) numero--;
        }
    }
}

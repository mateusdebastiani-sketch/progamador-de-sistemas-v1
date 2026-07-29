#include <stdio.h>

int calcularMDC(int a, int b);
int calcularMMC(int a, int b);
double calcularSoma(double a, double b);
double calcularSubtracao(double a, double b);
double calcularMultiplicacao(double a, double b);
double calcularDivisao(double a, double b);
double calcularPotenciacao(double base, int expoente);
double calcularRaizQuadrada(double numero);
long long calcularFatorialSimples(int n);
long long calcularFatorialDuplo(int n);
void resolverEquacaoSegundoGrau();

int main() {
    int opcao;
    
    do {
        printf("\n--------------------------------------------------------------------------------------------------------------\n");
        printf("|Bem vindo a Calculadora 1.0......................................................................................|\n");
        printf("|Escolha uma opcao...................................................................................................|\n");
        printf("--------------------------------------------------------------------------------------------------------------\n");
        printf("| 0 - MDC...................................................................................................|\n");
        printf("| 1 - MMC...................................................................................................|\n");
        printf("| 2 - Soma..................................................................................................|\n");
        printf("| 3 - Sair.....................................................................................................|\n");
        printf("| 4 - Divisao................................................................................................|\n");
        printf("| 5 - Subtracao...........................................................................................|\n");
        printf("| 6 - Potenciacao........................................................................................|\n");
        printf("| 7 - Multiplicacao......................................................................................|\n");
        printf("| 8 - Raiz Quadrada....................................................................................|\n");
        printf("| 9 - Fatorial Duplo (N!!) .............................................................................|\n");
        printf("| 10 - Fatorial Simples (N!) ..........................................................................|\n");
        printf("| 11 - Equacao do Segundo Grau........................................................................-\n");
        printf("--------------------------------------------------------------------------------------------------------------\n");
        printf("Digite a opcao desejada: ");
        scanf("%d", &opcao);
        
        switch (opcao) {
            case 0: {
                int a, b;
                printf("Digite dois numeros inteiros: ");
                scanf("%d %d", &a, &b);
                printf("MDC(%d, %d) = %d\n", a, b, calcularMDC(a, b));
                break;
            }
            case 1: {
                int a, b;
                printf("Digite dois numeros inteiros: ");
                scanf("%d %d", &a, &b);
                printf("MMC(%d, %d) = %d\n", a, b, calcularMMC(a, b));
                break;
            }
            case 2: {
                double a, b;
                printf("Digite dois numeros: ");
                scanf("%lf %lf", &a, &b);
                printf("Resultado: %.5f\n", calcularSoma(a, b));
                break;
            }
            case 3:
                printf("Saindo do programa...\n");
                break;
            case 4: {
                double a, b;
                printf("Digite o numerador e o denominador: ");
                scanf("%lf %lf", &a, &b);
                if (b == 0) {
                    printf("Erro: Divisao por zero nao permitida!\n");
                } else {
                    printf("Resultado: %.5f\n", calcularDivisao(a, b));
                }
                break;
            }
            case 5: {
                double a, b;
                printf("Digite dois numeros: ");
                scanf("%lf %lf", &a, &b);
                printf("Resultado: %.5f\n", calcularSubtracao(a, b));
                break;
            }
            case 6: {
                double base;
                int expoente;
                printf("Digite a base (double) e o expoente (inteiro): ");
                scanf("%lf %d", &base, &expoente);
                printf("Resultado: %.5f\n", calcularPotenciacao(base, expoente));
                break;
            }
            case 7: {
                double a, b;
                printf("Digite dois numeros: ");
                scanf("%lf %lf", &a, &b);
                printf("Resultado: %.5f\n", calcularMultiplicacao(a, b));
                break;
            }
            case 8: {
                double num;
                printf("Digite um numero: ");
                scanf("%lf", &num);
                if (num < 0) {
                    printf("Erro: Raiz quadrada de numero negativo nao existe no conjunto dos numeros reais!\n");
                } else {
                    printf("Resultado: %.5f\n", calcularRaizQuadrada(num));
                }
                break;
            }
            case 9: {
                int n;
                printf("Digite um numero inteiro para o Fatorial Duplo: ");
                scanf("%d", &n);
                if (n < 0) {
                    printf("Erro: Fatorial nao definido para numeros negativos.\n");
                } else {
                    printf("Fatorial Duplo (%d!!) = %lld\n", n, calcularFatorialDuplo(n));
                }
                break;
            }
            case 10: {
                int n;
                printf("Digite um numero inteiro para o Fatorial Simples: ");
                scanf("%d", &n);
                if (n < 0) {
                    printf("Erro: Fatorial nao definido para numeros negativos.\n");
                } else {
                    printf("Fatorial Simples (%d!) = %lld\n", n, calcularFatorialSimples(n));
                }
                break;
            }
            case 11:
                resolverEquacaoSegundoGrau();
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
        
    } while (opcao != 3);

    return 0;
}

int calcularMDC(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    
    while (b != 0) {
        int resto = a % b;
        a = b;
        b = resto;
    }
    return a;
}

int calcularMMC(int a, int b) {
    if (a == 0 || b == 0) return 0;
    int mdc = calcularMDC(a, b);
    long long produto = (long long)a * b;
    if (produto < 0) produto = -produto;
    return (int)(produto / mdc);
}

double calcularSoma(double a, double b) {
    return a + b;
}

double calcularSubtracao(double a, double b) {
    return a - b;
}

double calcularMultiplicacao(double a, double b) {
    return a * b;
}

double calcularDivisao(double a, double b) {
    return a / b;
}

double calcularPotenciacao(double base, int expoente) {
    double resultado = 1.0;
    int expPositivo = expoente < 0 ? -expoente : expoente;
    
    for (int i = 0; i < expPositivo; i++) {
        resultado *= base;
    }
    
    if (expoente < 0) {
        return 1.0 / resultado;
    }
    return resultado;
}

double calcularRaizQuadrada(double numero) {
    if (numero == 0) return 0.0;
    double x = numero;
    for (int i = 0; i < 100; i++) {
        x = 0.5 * (x + numero / x);
    }
    return x;
}

long long calcularFatorialSimples(int n) {
    if (n == 0 || n == 1) return 1;
    long long fat = 1;
    for (int i = 2; i <= n; i++) {
        fat *= i;
    }
    return fat;
}

long long calcularFatorialDuplo(int n) {
    if (n == 0 || n == 1) return 1;
    long long fat = 1;
    for (int i = n; i > 0; i -= 2) {
        fat *= i;
    }
    return fat;
}

void resolverEquacaoSegundoGrau() {
    double a, b, c;
    printf("Digite os coeficientes a, b e c da equacao (ax^2 + bx + c = 0): ");
    scanf("%lf %lf %lf", &a, &b, &c);
    
    if (a == 0) {
        printf("Erro: O coeficiente 'a' nao pode ser zero em uma equacao do segundo grau!\n");
        return;
    }
    
    double delta = calcularSubtracao(calcularPotenciacao(b, 2), calcularMultiplicacao(4, calcularMultiplicacao(a, c)));
    printf("Discriminante (Delta) = %.5f\n", delta);
    
    if (delta < 0) {
        printf("A equacao nao possui raizes reais (Delta negativo).\n");
    } else if (delta == 0) {
        double x = calcularDivisao(-b, calcularMultiplicacao(2, a));
        printf("A equacao possui uma raiz real unica: x = %.5f\n", x);
    } else {
        double raizDelta = calcularRaizQuadrada(delta);
        double x1 = calcularDivisao(calcularSoma(-b, raizDelta), calcularMultiplicacao(2, a));
        double x2 = calcularDivisao(calcularSubtracao(-b, raizDelta), calcularMultiplicacao(2, a));
        printf("A equacao possui duas raizes reais:\n");
        printf("x1 = %.5f\n", x1);
        printf("x2 = %.5f\n", x2);
    }
}
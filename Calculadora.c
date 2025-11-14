#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ---------- Prototipos ----------
int esRomano(const char *s);
int esBinario(const char *s);
int esOctal(const char *s);
int esHexadecimal(const char *s);
int romanoADecimal(const char *s);
int binarioADecimal(const char *s);
int octalADecimal(const char *s);
int hexadecimalADecimal(const char *s);
void decimalARomano(int num, char *res);
void decimalABinario(int num, char *res);
void decimalAOctal(int num, char *res);
void decimalAHexadecimal(int num, char *res);
int evaluarExpresion(char *tokens[], int tokenCount);

int main() {
    printf("## BIENVENIDO A LA CALCULADORA MULTIFORMATO ##\n");

    char expresion[256];
    printf("Ingrese la expresión (ejemplo: XXI + 20 - 10101001(2)):\n");
    printf("Formato Hexadecimal: 0x seguido del número (0xA)\n");
    printf("Formato Binario: número(2) (ej: 101(2))\n");
    printf("Formato Octal: número(8) (ej: 77(8))\n");
    printf("Formato Romano: solo letras romanas (ej: XV)\n> ");

    fgets(expresion, sizeof(expresion), stdin);
    expresion[strcspn(expresion, "\n")] = 0; // quitar salto de línea

    // Separar tokens (operandos y operadores)
    char *tokens[100];
    int tokenCount = 0;
    char *token = strtok(expresion, " ");
    while (token) {
        tokens[tokenCount++] = token;
        token = strtok(NULL, " ");
    }

    // Evaluar expresión
    int resultado = evaluarExpresion(tokens, tokenCount);

    printf("\nResultado en decimal: %d\n", resultado);

    // Mostrar en distintos formatos
    char romano[50], binario[50], octal[50], hexadecimal[50];
    if (resultado <= 0) strcpy(romano, "No representable");
    else decimalARomano(resultado, romano);

    decimalABinario(resultado, binario);
    decimalAOctal(resultado, octal);
    decimalAHexadecimal(resultado, hexadecimal);

    printf("En binario: %s(2)\n", binario);
    printf("En octal: %s(8)\n", octal);
    printf("En hexadecimal: 0x%s\n", hexadecimal);
    printf("En romano: %s\n", romano);

    return 0;
}

// ---------- Detectores ----------
int esRomano(const char *s) {
    for (int i = 0; s[i]; i++) {
        char c = toupper(s[i]);
        if (c!='I' && c!='V' && c!='X' && c!='L' && c!='C' && c!='D' && c!='M')
            return 0;
    }
    return 1;
}

int esBinario(const char *s) {
    int len = strlen(s);
    if (len < 4) return 0; // mínimo "0(2)"
    if (s[len-3] != '(' || s[len-2] != '2' || s[len-1] != ')') return 0;
    for (int i = 0; i < len-3; i++)
        if (s[i] != '0' && s[i] != '1') return 0;
    return 1;
}

int esOctal(const char *s) {
    int len = strlen(s);
    if (len < 4) return 0; // mínimo "0(8)"
    if (s[len-3] != '(' || s[len-2] != '8' || s[len-1] != ')') return 0;
    for (int i = 0; i < len-3; i++)
        if (s[i] < '0' || s[i] > '7') return 0;
    return 1;
}

int esHexadecimal(const char *s) {
    return (strlen(s) > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X'));
}

// ---------- Conversores a decimal ----------
int romanoADecimal(const char *s) {
    int valores[256];
    for (int i = 0; s[i]; i++) {
        switch (toupper(s[i])) {
            case 'I': valores[i] = 1; break;
            case 'V': valores[i] = 5; break;
            case 'X': valores[i] = 10; break;
            case 'L': valores[i] = 50; break;
            case 'C': valores[i] = 100; break;
            case 'D': valores[i] = 500; break;
            case 'M': valores[i] = 1000; break;
        }
    }
    int total = 0;
    for (int i = 0; s[i]; i++) {
        if (valores[i] < valores[i+1])
            total -= valores[i];
        else
            total += valores[i];
    }
    return total;
}

int binarioADecimal(const char *s) {
    int len = strlen(s);
    int val = 0;
    for (int i = 0; i < len-3; i++) // ignorar "(2)"
        val = val * 2 + (s[i]-'0');
    return val;
}

int octalADecimal(const char *s) {
    int len = strlen(s);
    int val = 0;
    for (int i = 0; i < len-3; i++) // ignorar "(8)"
        val = val * 8 + (s[i]-'0');
    return val;
}

int hexadecimalADecimal(const char *s) {
    int val = 0;
    if (strlen(s) > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        sscanf(s + 2, "%x", &val);
    else
        sscanf(s, "%x", &val);
    return val;
}

// ---------- Conversores desde decimal ----------
void decimalARomano(int num, char *res) {
    if(num<=0) { strcpy(res,""); return; }
    struct {int val; const char *rom;} map[] = {
        {1000,"M"},{900,"CM"},{500,"D"},{400,"CD"},{100,"C"},{90,"XC"},
        {50,"L"},{40,"XL"},{10,"X"},{9,"IX"},{5,"V"},{4,"IV"},{1,"I"}
    };
    res[0]='\0';
    for (int i=0; i<13; i++)
        while (num >= map[i].val) {
            strcat(res, map[i].rom);
            num -= map[i].val;
        }
}

void decimalABinario(int num, char *res) {
    if(num==0) { strcpy(res,"0"); return; }
    char temp[50]; int i=0;
    unsigned int n = (unsigned int)num; // para negativos
    while(n>0) { temp[i++]=(n%2)+'0'; n/=2; }
    temp[i]='\0';
    for(int j=0;j<i;j++) res[j]=temp[i-j-1];
    res[i]='\0';
}

void decimalAOctal(int num, char *res) {
    sprintf(res, "%o", num);
}

void decimalAHexadecimal(int num, char *res) {
    sprintf(res, "%X", num);
}

// ---------- Evaluación de expresión ----------
int evaluarExpresion(char *tokens[], int tokenCount) {
    int resultado = 0;
    int operador = 1; // + por defecto
    for (int i = 0; i < tokenCount; i++) {
        char *tok = tokens[i];
        int valor = 0;
        
        if (strcmp(tok, "+") == 0) operador = 1;
        else if (strcmp(tok, "-") == 0) operador = 2;
        else if (strcmp(tok, "*") == 0) operador = 3;
        else if (strcmp(tok, "/") == 0) operador = 4;
        else { // Es operando
            if (esRomano(tok)) valor = romanoADecimal(tok);
            else if (esBinario(tok)) valor = binarioADecimal(tok);
            else if (esOctal(tok)) valor = octalADecimal(tok);
            else if (esHexadecimal(tok)) valor = hexadecimalADecimal(tok);
            else valor = atoi(tok);

            switch(operador) {
                case 1: resultado += valor; break;
                case 2: resultado -= valor; break;
                case 3: resultado *= valor; break;
                case 4: 
                    if (valor != 0) resultado /= valor;
                    else { printf("Error: División por cero\n"); exit(1); }
                    break;
            }
        }
    }
    return resultado;
}

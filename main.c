#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AREAS 5
#define DIAS 30
#define LIMITE_PM 25.0

typedef struct {
    float co2, so2, no2, particulas;
} Registro;

typedef struct {
    char nombre[50];
    Registro historial[DIAS];
    Registro actual;
} Sector;

float calcularPrediccion(Sector *s) {
    float suma = 0.0, total = 0.0;
    for (int i = 0; i < DIAS; i++) {
        float peso = (float)(i + 1);
        suma += s->historial[i].particulas * peso;
        total += peso;
    }
    return suma / total;
}

void evaluarAlertas(Sector *s, float prediccion, FILE *f) {
    fprintf(f, "\n--- ALERTAS EN %s ---\n", s->nombre);
    if (s->actual.particulas > LIMITE_PM)
        fprintf(f, "⚠️ Valor actual (%.2f) excede el límite permitido.\n", s->actual.particulas);
    if (prediccion > LIMITE_PM)
        fprintf(f, "⚠️ Predicción para 24h (%.2f) supera el umbral.\n", prediccion);
}

void sugerencias(Sector *s, float prediccion, FILE *f) {
    fprintf(f, "\n--- ACCIONES RECOMENDADAS ---\n");
    if (s->actual.particulas > LIMITE_PM || prediccion > LIMITE_PM) {
        fprintf(f, "- Restringir vehículos en %s\n", s->nombre);
        fprintf(f, "- Controlar emisiones industriales\n");
        fprintf(f, "- Minimizar actividad al aire libre\n");
    } else {
        fprintf(f, "- Condiciones dentro del rango seguro.\n");
    }
}

void generarReporte(Sector *s, FILE *f) {
    fprintf(f, "\n============================\n");
    fprintf(f, "Ubicación: %s\n", s->nombre);
    fprintf(f, "PM2.5 actual: %.2f µg/m3\n", s->actual.particulas);
    float p = calcularPrediccion(s);
    fprintf(f, "Predicción 24h: %.2f µg/m3\n", p);
    evaluarAlertas(s, p, f);
    sugerencias(s, p, f);
    fprintf(f, "============================\n");
}

void cargarHistorial(Sector *s, FILE *archivo) {
    for (int i = 0; i < DIAS; i++) {
        fscanf(archivo, "%f %f %f %f",
               &s->historial[i].co2,
               &s->historial[i].so2,
               &s->historial[i].no2,
               &s->historial[i].particulas);
    }
}

float leerDato(const char *nombre) {
    float entrada;
    int intentos = 0;
    while (1) {
        printf("PM2.5 actual para %s (0 a 500): ", nombre);
        int ok = scanf("%f", &entrada);
        while (getchar() != '\n');
        if (ok == 1 && entrada >= 0 && entrada <= 500) return entrada;
        printf("❌ Entrada inválida. Intente nuevamente.\n");
        if (++intentos >= 5) {
            printf("⚠️ Se usará valor por defecto: 0.\n");
            return 0.0;
        }
    }
}

int main() {
    Sector zonas[AREAS] = {
        { "Tumbaco" },
        { "Calderón" },
        { "Comité del Pueblo" },
        { "Valle de los Chillos" },
        { "Centro Histórico" }
    };

    FILE *arch = fopen("historico.txt", "r");
    if (!arch) {
        printf("No se pudo abrir historico.txt\n");
        return 1;
    }

    for (int i = 0; i < AREAS; i++) {
        cargarHistorial(&zonas[i], arch);
    }
    fclose(arch);

    for (int i = 0; i < AREAS; i++) {
        zonas[i].actual.particulas = leerDato(zonas[i].nombre);
        zonas[i].actual.co2 = 0;
        zonas[i].actual.so2 = 0;
        zonas[i].actual.no2 = 0;
    }

    FILE *salida = fopen("reporte_contaminacion.txt", "w");
    if (!salida) {
        printf("No se pudo generar el reporte.\n");
        return 1;
    }

    for (int i = 0; i < AREAS; i++) {
        generarReporte(&zonas[i], salida);
    }

    fclose(salida);
    printf("\n✅ Reporte creado: reporte_contaminacion.txt\n");
    return 0;
}

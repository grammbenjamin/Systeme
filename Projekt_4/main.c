#include <stdio.h>
#include <stdbool.h>

// Anfangstemperatur Innen
const double startTemp = 21;
// Zeitintervall in Sekunden
const double zeitSchritt = 60;
// Wärmeverlustkoeffizient
const double verlustKoeff = 30;
// Maximale Heizleistung
const double maxLeistung = 2000;
// Wärmekapazität
const double waermeKap = 4000000;
// Außentemperatur
const double aussenTemp = 12;
// Solltemperatur
const double sollTemp = 21;

// PID-Konstanten
const double kpWert = 20.0;
const double kiWert = 0.001;
const double kdWert = 100.0;

// PID-Zustand
double fehlerSumme = 0;
double vorherigerFehler = 0;

// Aktuelle Innentemperatur
double innenTemp = 21;

// Heizleistung zwischen 0 und 1
double heizStufe = 0;

double reglerBerechnen(void)
{
    double fehler = sollTemp - innenTemp;

    double pAnteil = kpWert * fehler;

    fehlerSumme += fehler * zeitSchritt;
    double iAnteil = kiWert * fehlerSumme;

    double dAnteil = kdWert * (fehler - vorherigerFehler) / zeitSchritt;

    vorherigerFehler = fehler;

    double stellgroesse = pAnteil + iAnteil + dAnteil;

    stellgroesse = stellgroesse / 100.0;

    if (stellgroesse > 1.0)
        stellgroesse = 1.0;

    if (stellgroesse < 0.0)
        stellgroesse = 0.0;

    return stellgroesse;
}

int main(void)
{
    vorherigerFehler = sollTemp - innenTemp;

    printf("Zeit [min];Temperatur [°C];Heizung [%%]\n");

    for (int schritt = 0; schritt < 24 * 60; schritt++)
    {
        heizStufe = reglerBerechnen();

        innenTemp += ((maxLeistung * heizStufe - verlustKoeff * (innenTemp - aussenTemp)) * zeitSchritt) / waermeKap;

        printf("%d;%.4f;%.2f\n", schritt, innenTemp, heizStufe * 100);
    }

    return 0;
}
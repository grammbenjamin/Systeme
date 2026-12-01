#include <stdio.h>

typedef struct {
    double kp;
    double ki;
    double kd;
    double dt;
    double integral;
    double letzter_fehler;
} PidRegler;

typedef struct {
    double temperatur;
    double kapazitaet;
    double verlustrate;
    double max_leistung;
    double aussentemp;
} RaumModell;

static double begrenzen(double wert, double min_wert, double max_wert)
{
    if (wert < min_wert) {
        return min_wert;
    }
    if (wert > max_wert) {
        return max_wert;
    }
    return wert;
}

static double pid_aktualisieren(PidRegler *regler, double sollwert, double istwert)
{
    double regelabweichung = sollwert - istwert;

    double anteil_p = regler->kp * regelabweichung;

    regler->integral += regelabweichung * regler->dt;
    double anteil_i = regler->ki * regler->integral;

    double ableitung = (regelabweichung - regler->letzter_fehler) / regler->dt;
    double anteil_d = regler->kd * ableitung;

    regler->letzter_fehler = regelabweichung;

    double ausgang_prozent = anteil_p + anteil_i + anteil_d;
    double stellung = ausgang_prozent * 0.01;

    return begrenzen(stellung, 0.0, 1.0);
}

static void raum_fortschreiben(RaumModell *raum, double heizanteil, double dt)
{
    double zugeführte_waerme = raum->max_leistung * heizanteil;
    double abgegebene_waerme = raum->verlustrate * (raum->temperatur - raum->aussentemp);
    double bilanz = zugeführte_waerme - abgegebene_waerme;

    raum->temperatur += (bilanz * dt) / raum->kapazitaet;
}

int main(void)
{
    const double start_temperatur = 21.0;
    const double soll_temperatur = 21.0;
    const int minuten_pro_tag = 24 * 60;

    PidRegler regler = {
        .kp = 20.0,
        .ki = 0.001,
        .kd = 100.0,
        .dt = 60.0,
        .integral = 0.0,
        .letzter_fehler = soll_temperatur - start_temperatur
    };

    RaumModell raum = {
        .temperatur = start_temperatur,
        .kapazitaet = 4000000.0,
        .verlustrate = 30.0,
        .max_leistung = 2000.0,
        .aussentemp = 12.0
    };

    printf("Zeit [min];Temperatur [°C];Heizung [%%]\n");

    for (int minute = 0; minute < minuten_pro_tag; ++minute) {
        double heizgrad = pid_aktualisieren(&regler, soll_temperatur, raum.temperatur);
        raum_fortschreiben(&raum, heizgrad, regler.dt);

        printf("%d;%.4f;%.2f\n", minute, raum.temperatur, heizgrad * 100.0);
    }

    return 0;
}
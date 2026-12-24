#include <stdio.h>
#include <math.h>
#define PI 3.14
double signal(double ti, double T1, double T2,
              double T3, double T4,
              double A1, double A2, double A3)
{
    double Tc, t, tk, s;
    // Продолжительность периода
    Tc = T1 + T2 + T3 + T4;
    // Локальное время внутри периода
    t = fmod(ti, Tc);
    // Первый участок
    if (t < T1)
    {
        s = A3;
    }
    // Второй участок: возрастание
    else if (t < T1 + T2)
    {
        tk = t - T1;
        s = A2 + (A1 - A2) / 2.0 *
            (1.0 - cos(PI * tk / T2));
    }
    // Третий участок: убывание
    else if (t < T1 + T2 + T3)
    {
        tk = t - T1 - T2;
        s = A2 + (A1 - A2) / 2.0 *
            (1.0 + cos(PI * tk / T3));
    }
    // Четвертый участок
    else
    {
        s = A3;
    }
    return s;
}
int main()
{
   
    double A1 = 1.4;
    double A2 = 1.2;
    double A3 = 0.0;
    double T1 = 0.2;
    double T2 = 0.3;
    double T3 = 0.4;
    double T4 = 0.25;

    double dt = 0.001;
    double Tc = T1 + T2 + T3 + T4;

    int N = (int)round(Tc / dt);
    double t, s;

    FILE *file = fopen("signal_C.txt", "w");
    if (file == NULL)
    {
        printf("Ошибка открытия файла сигнала!\n");
        return 1;
    }
    for (int i = 0; i < N; i++)
    {
        t = i * dt;
        s = signal(t, T1, T2, T3, T4, A1, A2, A3);
        fprintf(file, "%.6f %.10f\n", t, s);
    }
    fclose(file);
    // Расчет спектра сигнала
    FILE *spec = fopen("spectrum_C.txt", "w");
    if (spec == NULL)
    {
        printf("Ошибка открытия файла спектра!\n");
        return 1;
    }
    for (int k = 0; k < N / 2; k++)
    {
        double re = 0.0;
        double im = 0.0;
        for (int i = 0; i < N; i++)
        {
            double s = signal(i * dt, T1, T2, T3, T4,
                              A1, A2, A3);
            double angle = 2.0 * PI * k * i / N;
            re += s * cos(angle);
            im -= s * sin(angle);
        }
        double f = (double)k / (N * dt);
        double P = sqrt(re * re + im * im) / N;
        fprintf(spec, "%.10f %.15f\n", f, P);
    }
    fclose(spec);
    // Расчет автокорреляционной функции
    FILE *acf = fopen("autocorrelation_C.txt", "w");
    if (acf == NULL)
    {
        printf("Ошибка открытия файла АКФ!\n");
        return 1;
    }
    for (int lag = -(N - 1); lag < N; lag++)
    {
        double R = 0.0;
        for (int i = 0; i < N; i++)
        {
            int j = i + lag;
            if (j >= 0 && j < N)
            {
                double s1 = signal(i * dt, T1, T2, T3, T4,
                                   A1, A2, A3);
                double s2 = signal(j * dt, T1, T2, T3, T4,
                                   A1, A2, A3);
                R += s1 * s2;
            }
        }
        R *= dt;
        if (fabs(R) < 1e-12)
            R = 0.0;
        fprintf(acf, "%.6f %.15f\n", lag * dt, R);
    }
    fclose(acf);
    // Вывод информации
    printf("Моделирование завершено.\n");
    printf("Период сигнала: %.2f c\n", Tc);
    printf("Количество точек: %d\n", N);
    printf("Сигнал: signal_C.txt\n");
    printf("Спектр: spectrum_C.txt\n");
    printf("АКФ: autocorrelation_C.txt\n");
    return 0;
}
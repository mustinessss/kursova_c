
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

// Функция формирования сигнала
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
    // Параметры варианта №5
    double A1 = 1.4;
    double A2 = 1.2;
    double A3 = 0.0;

    double T1 = 0.2;
    double T2 = 0.3;
    double T3 = 0.4;
    double T4 = 0.25;

    // Параметры моделирования
    double dt = 0.001;
    double Tc = T1 + T2 + T3 + T4;
    double Tizm = 3.0 * Tc;

    int N = (int)(Tizm / dt + 0.5);

    double t, s;

    // Открытие файла для записи
    FILE *file = fopen("signal_C.txt", "w");

    if (file == NULL)
    {
        printf("Ошибка открытия файла!\n");
        return 1;
    }

    // Формирование и запись сигнала
    for (int i = 0; i <= N; i++)
    {
        t = i * dt;

        s = signal(t, T1, T2, T3, T4,
                   A1, A2, A3);

        fprintf(file, "%.6f %.10f\n", t, s);
    }

    fclose(file);

    printf("Моделирование завершено.\n");
    printf("Период сигнала: %.2f c\n", Tc);
    printf("Время моделирования: %.2f c\n", Tizm);
    printf("Количество точек: %d\n", N + 1);
    printf("Результаты записаны в signal_C.txt\n");

    return 0;
}

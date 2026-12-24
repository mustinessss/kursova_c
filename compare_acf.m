clear;
clc;
close all;

% Формируем сигнал MATLAB
spectrum;

% Рассчитываем АКФ MATLAB
R = xcorr(s) * dt;
R(abs(R) < 1e-12) = 0;

% Загружаем АКФ из C
data = readmatrix('autocorrelation_C.txt');

tau = data(:,1);
R_C = data(:,2);

% Разность АКФ
difference = R(:) - R_C;

% Сравнение АКФ
figure;
plot(tau, R, 'b', 'LineWidth', 1.5);
hold on;
plot(tau, R_C, 'r--', 'LineWidth', 1.5);
grid on;
xlabel('Временной сдвиг, с');
ylabel('АКФ, В^2·с');
title('Сравнение АКФ C и MATLAB');
legend('MATLAB', 'C');

% График разности
figure;
plot(tau, difference, 'LineWidth', 1.5);
grid on;
ylim([-1e-12 1e-12]);
xlabel('Временной сдвиг, с');
ylabel('Разность, В^2·с');
title('Разность АКФ C и MATLAB');

disp(['Максимальная ошибка: ', ...
    num2str(max(abs(difference)))]);
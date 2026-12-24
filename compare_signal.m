% Загрузка результатов
data_C = readmatrix('signal_C.txt');
data_MATLAB = readmatrix('signal_MATLAB.txt');

t_C = data_C(:,1);
s_C = data_C(:,2);

t_MATLAB = data_MATLAB(:,1);
s_MATLAB = data_MATLAB(:,2);

% Вычисление погрешности
difference = s_C - s_MATLAB;
max_error = max(abs(difference));

fprintf('Количество отсчетов: %d\n', length(s_C));
fprintf('Максимальная погрешность: %.12e В\n', max_error);

% Сравнение сигналов
figure;

plot(t_C, s_C, 'b', 'LineWidth', 1.5);
hold on;
plot(t_MATLAB, s_MATLAB, 'r--', 'LineWidth', 1.2);

grid on;
xlabel('Время, с');
ylabel('Амплитуда, В');
title('Сравнение сигналов C и MATLAB');

legend('C', 'MATLAB');
xlim([0 1.15]);

difference_V = difference;

% График разности
figure;
plot(t_C, difference_V, 'b', 'LineWidth', 1.5);
grid on;
xlabel('Время, с');
ylabel('Разность, В');
title('Разность сигналов C и MATLAB');
ylim([-1e-6 1e-6]);
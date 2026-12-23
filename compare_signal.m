% Загрузка данных
data_C = readmatrix('signal_C.txt');
data_MATLAB = readmatrix('signal_MATLAB.txt');

% Разделение столбцов
t_C = data_C(:,1);
s_C = data_C(:,2);

t_MATLAB = data_MATLAB(:,1);
s_MATLAB = data_MATLAB(:,2);

% Проверка количества точек
fprintf('Количество точек C: %d\n', length(s_C));
fprintf('Количество точек MATLAB: %d\n', length(s_MATLAB));

% Разность сигналов
difference = s_C - s_MATLAB;
fprintf('Максимальная разность: %.15e\n', max(abs(difference)));
fprintf('Минимальная разность: %.15e\n', min(difference));
fprintf('Средняя разность: %.15e\n', mean(difference));

% Масштабирование графика разности
figure;
plot(t_C, difference, 'k');
grid on;
xlabel('Время, с');
ylabel('Разность, В');
title('Разность сигналов');
ylim([-1e-9 1e-9]);
% Максимальная абсолютная погрешность
max_error = max(abs(difference));

fprintf('Максимальная погрешность: %.12e\n', max_error);

% Построение графиков
figure;

plot(t_C, s_C, 'm', 'LineWidth', 1.5);
hold on;

plot(t_MATLAB, s_MATLAB, 'r--', 'LineWidth', 1.2);

grid on;
xlabel('Время, с');
ylabel('Амплитуда, В');
title('Сравнение сигналов C и MATLAB');

legend('C', 'MATLAB');

% График разности
figure;

plot(t_C, difference, 'b', 'LineWidth', 1.2);

grid on;
xlabel('Время, с');
ylabel('Разность, В');
title('Разность сигналов C и MATLAB');
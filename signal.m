
function s = signal(ti, T1, T2, T3, T4, A1, A2, A3)

    % Продолжительность сигнала
    Tc = T1 + T2 + T3 + T4;

    % Если время выходит за пределы сигнала
    if ti < 0 || ti > Tc
        s = A3;
        return;
    end

    % Первый участок: постоянный уровень A3
    if ti < T1
        s = A3;

    % Второй участок: возрастание от A2 до A1
    elseif ti < T1 + T2
        tk = ti - T1;

        s = A2 + (A1 - A2)/2 * ...
            (1 - cos(pi * tk / T2));

    % Третий участок: убывание от A1 до A2
    elseif ti < T1 + T2 + T3
        tk = ti - T1 - T2;

        s = A2 + (A1 - A2)/2 * ...
            (1 + cos(pi * tk / T3));

    % Четвертый участок: постоянный уровень A3
    else
        s = A3;
    end

end

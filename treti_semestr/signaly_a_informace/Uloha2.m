clear; clc;

fileID = fopen('seznam_obrazku.txt', 'r');
textdata = textscan(fileID, '%s');
fclose(fileID);
fileNames = string(textdata{:});
numFiles = size(fileNames, 1);

x = zeros(40, 32, 32);
v = zeros(60, 32, 32);
test_trida = zeros(1, 40);
tren_trida = zeros(1, 60);

idx_test = 1;
idx_tren = 1;

for k = 1:numFiles
    nazev = char(fileNames(k));
    obrazek = double(imread(nazev));
    trida = str2double(nazev(2));
    
    if contains(nazev, ["_s01", "_s02", "_s03", "_s04"])
        x(idx_test, :, :) = obrazek;
        test_trida(idx_test) = trida;
        idx_test = idx_test + 1;
    else
        v(idx_tren, :, :) = obrazek;
        tren_trida(idx_tren) = trida;
        idx_tren = idx_tren + 1;
    end
end

N = size(x, 1);
M = size(v, 1);

pocet_pokusu = 0;
pocet_spravnych = 0;

for i = 1:N
    test_obr = x(i, :, :);
    dist = zeros(1, M);
    
    for j = 1:M
        tren_obr = v(j, :, :);
        dist(j) = sum(abs(test_obr - tren_obr), "all");
    end
    
    [min_dist, index] = min(dist);
    nejblizsi_trida = tren_trida(index);
    
    if test_trida(i) == nejblizsi_trida
        pocet_spravnych = pocet_spravnych + 1;
    end
    pocet_pokusu = pocet_pokusu + 1;
end

skore = (pocet_spravnych / pocet_pokusu) * 100;
disp(['Úspěšnost (vzory) = ', num2str(skore), ' %']);

centroidy = zeros(10, 32, 32);
centroid_trida = 0:9;

for c = 0:9
    centroidy(c + 1, :, :) = mean(v(tren_trida == c, :, :), 1);
end

pocet_pokusu_c = 0;
pocet_spravnych_c = 0;

for i = 1:N
    test_obr = x(i, :, :);
    dist_c = zeros(1, 10);
    
    for c = 1:10
        dist_c(c) = sum(abs(test_obr - centroidy(c, :, :)), "all");
    end
    
    [min_dist_c, index_c] = min(dist_c);
    nejblizsi_trida_c = centroid_trida(index_c);
    
    if test_trida(i) == nejblizsi_trida_c
        pocet_spravnych_c = pocet_spravnych_c + 1;
    end
    pocet_pokusu_c = pocet_pokusu_c + 1;
end

skore_c = (pocet_spravnych_c / pocet_pokusu_c) * 100;
disp(['Úspěšnost (centroidy) = ', num2str(skore_c), ' %']);
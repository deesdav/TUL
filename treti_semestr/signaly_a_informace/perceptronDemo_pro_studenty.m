function plotSamples (samplesA, samplesB)
    % vykresli ruznymi barvami vzorky 2 trid
    clf
    plot(samplesA(:,1),samplesA(:,2),'o', 'MarkerFaceColor',[1 0 0]);
    hold on
    plot(samplesB(:,1),samplesB(:,2),'o', 'MarkerFaceColor',[1 1 0]);
    hold on
    xlabel ('x1')
    ylabel ('x2')
    xlim ([0, 10])
    ylim ([0, 10])
end

function plotDivideLine (w)
    % vykresli rozdelujici primku z hodnot w
    % primku urcime 2 body, např. se souradnicemi x1 = 0 a x1 = 10,
    % k nimz dopocitame odpovidajici souradnice x2 
    x1 = [0, 10];
    x2 = (-w(1)* x1 -w(3))/w(2);
    plot (x1, x2, 'b')
    Title   = sprintf('Linear classifier parameters: %0.2f x_1 + %0.2f x_2 + %0.2f = 0', w(1), w(2), w(3));
    title(Title );
end

function [samplesA, samplesB, classA, classB] = generateTwoClassData (number, meanA, meanB, sigmaA, sigmaB)
    % funkce nahodne vygeneruje data patrici do 2 trid,
    % kazda trida je charakterizovana svym centroidem (meanA a meanB) a matici rozpotylu (sigmaA a sigmaB) 
    numA = number/2; 
    numB = number - numA;
    samplesA = mvnrnd(meanA, sigmaA, numA);  % vygeneruje vzorky dane tridy nahodnym gaussovskym generatorem
    samplesB = mvnrnd(meanB, sigmaB, numB);
    classA = ones (numA,1);        % trida A je oznacena +1
    classB = ones (numB,1) * (-1); % trida B je oznacena -1
end

function w = trainPerceptron (xTrain, xClass, lambda, w, maxIter, objectA, objectB )
    % funkce iterativne trenuje klasifikator presne podle prezentace
    for iter = 1 : maxIter; % pocet iteraci je omezen hodnotou maxIter
        lambda = lambda * 0.9  % lambda snizujeme s kazdou dalsi iteraci
        for i=1:size (xTrain, 1); % v kazde iteraci 
            x = xTrain(i,:);
            ys = xClass(i);
            y = sign(x * w');
            if y ~= ys
               w = w + (ys - y) * x * lambda;
               plotSamples (objectA, objectB)
               plotDivideLine (w)
               pause (0.1)    % nastaveni rychlosti animace
            end
        end
     end
end

%        ZDE ZACINA HLAVNI PROGRAM 

clear all; close all; clc;

% vygenerujeme vzorky ze dvou trid pro trenovani  
numSamples = 100;
meanA = [5 7]; sigmaA = [2.6 0; 0 1.2];
meanB = [2 3]; sigmaB = [1.7 0; 0 1.0];
[samplesA, samplesB, classA, classB] = generateTwoClassData (numSamples, meanA, meanB, sigmaA, sigmaB);

% z vygenerovanych vzorku obou trid sestavime trenovaci sadu 
% a zaroven k priznakum x1 a x2 pridame treti priznak rovny 1
xTrain = [samplesA; samplesB];
xTrain = [xTrain ones(numSamples,1)];
classTrain = [classA; classB];

% trenovani perceptronu
wInit = [0, 1, -1] % pocatecni hodnoty vah
lambda = 0.01;  % pocatecni hodnota uciciho faktoru
maxIter = 50;  % maximalni pocet iteraci pri trenovani
w = trainPerceptron (xTrain, classTrain, lambda, wInit, maxIter, samplesA, samplesB) % vysledkem trenovani je vektor w


% ------- Samostatna prace pro studenty -----

[correct, all] = testPerceptron(xTrain, classTrain, w);
trainAccuracy = correct / all * 100;
disp(['Procento spravne klasifikovanych trenovacich vzorku = ', num2str(trainAccuracy), ' %']);

numTestSamples = 50;
[samplesTestA, samplesTestB, classTestA, classTestB] = generateTwoClassData(numTestSamples, meanA, meanB, sigmaA, sigmaB);

xTest = [samplesTestA; samplesTestB];
xTest = [xTest, ones(numTestSamples, 1)];
classTest = [classTestA; classTestB];

[correctTest, allTest] = testPerceptron(xTest, classTest, w);
testAccuracy = correctTest / allTest * 100;
disp(['Procento spravne klasifikovanych testovacich vzorku = ', num2str(testAccuracy), ' %']);

figure(2);
plotSamples(samplesTestA, samplesTestB);
plotDivideLine(w);

function [correct, all] = testPerceptron(samples, class, w)
    all = size(samples, 1);
    correct = 0;
    for i = 1:all
        x = samples(i, :);
        ys = class(i);
        y = sign(x * w');
        if y == ys
            correct = correct + 1;
        end
    end
end
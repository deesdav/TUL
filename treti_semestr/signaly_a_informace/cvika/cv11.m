clear; clc; close all;

[noisy_speech, Fs] = audioread('noisy_speech.wav');

fir_data = load('filtr_fir.mat');
iir_data = load('filtr_iir.mat');

fir_speech = filter(fir_data.Num, 1, noisy_speech);
iir_speech = filter(iir_data.Num, iir_data.Den, noisy_speech);

f = 0 : 10 : Fs/2;

H_fir = freqz(fir_data.Num, 1, f, Fs);
H_iir = freqz(iir_data.Num, iir_data.Den, f, Fs);

figure(1);
subplot(2, 1, 1);
plot(f, 20*log10(abs(H_fir)), 'b', 'LineWidth', 1.5);
grid on;
xlabel('Frekvence [Hz]');
ylabel('Amplituda [dB]');
title('Frekvenční charakteristika FIR filtru');
ylim([-100 5]);

subplot(2, 1, 2);
plot(f, 20*log10(abs(H_iir)), 'r', 'LineWidth', 1.5);
grid on;
xlabel('Frekvence [Hz]');
ylabel('Amplituda [dB]');
title('Frekvenční charakteristika IIR filtru');
ylim([-100 5]);

figure(2);
subplot(3, 1, 1);
spectrogram(noisy_speech, hamming(256), 128, 256, Fs, 'yaxis');
title('Původní zašuměný signál (noisy\_speech)');

subplot(3, 1, 2);
spectrogram(fir_speech, hamming(256), 128, 256, Fs, 'yaxis');
title('Signál po filtraci FIR (fir\_speech)');

subplot(3, 1, 3);
spectrogram(iir_speech, hamming(256), 128, 256, Fs, 'yaxis');
title('Signál po filtraci IIR (iir\_speech)');

pauza = length(noisy_speech)/Fs + 0.2;

disp('Přehrávám původní signál (noisy_speech)...');
sound(noisy_speech, Fs);
pause(pauza);

disp('Přehrávám FIR filtrovaný signál (fir_speech)...');
sound(fir_speech, Fs);
pause(pauza);

disp('Přehrávám IIR filtrovaný signál (iir_speech)...');
sound(iir_speech, Fs);
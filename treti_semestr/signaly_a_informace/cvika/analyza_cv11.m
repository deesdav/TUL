clear; clc; close all;

[x, Fs] = audioread('noisy_speech.wav');

figure(1);
subplot(2, 1, 1);
spectrogram(x, hamming(256), 128, 256, Fs, 'yaxis');
title('Spektrogram: noisy\_speech');

N = length(x);
f = (0 : N/2) * (Fs / N);
X = abs(fft(x)) / N;
X_one = X(1 : N/2 + 1);

subplot(2, 1, 2);
plot(f, 20*log10(X_one));
grid on;
xlabel('Frekvence [Hz]');
ylabel('Amplituda [dB]');
title('Amplitudové spektrum (FFT)');

sound(x, Fs);
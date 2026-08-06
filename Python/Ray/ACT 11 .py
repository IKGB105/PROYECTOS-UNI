#!/usr/bin/env python3
"""
freq_response_lab.py

Full automatic lab simulation for "Práctica 7: Respuesta en frecuencia".

Generates:
 - Square wave (5 V amplitude) at f0 (10 kHz).
 - Sawtooth wave at f0 (10 kHz).
Computes:
 - Analytic Fourier series coefficients for square and sawtooth.
 - Numerical FFT spectra.
 - RC low-pass and high-pass transfer functions H(jw).
 - Y(jw) = X(jw)*H(jw) and reconstruction y(t) by IFFT.
Plots:
 - Time signals, magnitude & phase of X, H, Y, and reconstructed outputs.
"""
import numpy as np
import matplotlib.pyplot as plt
from scipy import signal
from numpy.fft import fft, ifft, fftfreq, fftshift

# -------------------------
# PARAMETERS (easy to change)
# -------------------------
f0 = 10_000.0         # fundamental frequency in Hz (10 kHz)
A_in = 5.0            # amplitude (peak) of square wave in Volts
duration_periods = 5  # how many periods to simulate in time domain
R = 1e3               # resistance in ohms (1 kohm)
C = 1e-7              # capacitance in farads (100 nF)
fs = 1_000_000        # sampling frequency in Hz (1 MHz) -> high resolution
n_harmonics = 51      # number of harmonics to show/compute (odd harmonics for square)
plot_fmax = 200_000   # maximum freq to display in plots (Hz)
save_figs = True      # also save plots as PNG

# -------------------------
# Derived params
# -------------------------
T0 = 1.0 / f0
duration = duration_periods * T0
t = np.arange(0, duration, 1.0 / fs)
N = len(t)
print(f"Sampling: fs={fs} Hz, duration={duration:.6f} s, N={N} samples")

# -------------------------
# Helper: analytic Fourier series
# -------------------------
def square_analytic_coeffs(A, n_terms):
    """
    Analytic FS coefficients for a +/-A square wave (odd harmonics only)
    x(t) = (4A/pi) * sum_{k=1,3,5...} (1/k) sin(k omega0 t)
    Returns arrays of harmonic indices (n) and complex coefficients Cn for sine series:
      for representation X(jw) discrete at harmonics n*omega0.
    We'll return Cn such that X_n = Cn (for positive n); negative harmonics are conjugates (real odd function).
    """
    ns = np.arange(1, n_terms + 1)
    # Keep only odd harmonics
    odd_mask = (ns % 2 == 1)
    ks = ns[odd_mask]
    Ck = (4 * A / np.pi) * (1.0 / ks)  # amplitude of sine term (real), phase = 0 for sine here
    # We'll return as complex coefficients for positive harmonics (pure imaginary in complex exponential form),
    # but for many uses magnitude is sufficient.
    return ks, Ck

def sawtooth_analytic_coeffs(A, n_terms):
    """
    Analytic FS coefficients for a symmetric sawtooth from -A to +A:
      x(t) = (2A/pi) * sum_{n=1..inf} (-1)^{n+1} (1/n) * sin(n omega0 t)
    Returns positive harmonic indices and amplitudes.
    """
    ns = np.arange(1, n_terms + 1)
    Cn = (2 * A / np.pi) * ((-1) ** (ns + 1)) / ns
    return ns, Cn

# -------------------------
# Generate time signals
# -------------------------
# Square wave: values +/-A_in
x_square = A_in * signal.square(2 * np.pi * f0 * t)
# Sawtooth: range -A_in..+A_in
x_saw = A_in * signal.sawtooth(2 * np.pi * f0 * t, width=1.0)  # standard sawtooth (-1..1) * A_in

# -------------------------
# FFT (numerical spectra)
# -------------------------
def compute_fft(x, fs):
    N = len(x)
    X = fft(x)
    freqs = fftfreq(N, d=1.0/fs)
    # Shift for plotting centered around zero
    return freqs, X

freqs, Xs = compute_fft(x_square, fs)
_, Xsaw = compute_fft(x_saw, fs)

# Work with positive frequencies for plotting
pos_mask = freqs >= 0
f_pos = freqs[pos_mask]
X_pos = Xs[pos_mask]
Xsaw_pos = Xsaw[pos_mask]

# Convert to angular frequency for transfer functions
omega = 2 * np.pi * f_pos

# -------------------------
# Transfer functions (analytic)
# -------------------------
# Low-pass RC: H_lp(jw) = 1 / (1 + j w R C)
# High-pass RC: H_hp(jw) = j w R C / (1 + j w R C)
RC = R * C
H_lp = 1.0 / (1.0 + 1j * omega * RC)
H_hp = (1j * omega * RC) / (1.0 + 1j * omega * RC)

# -------------------------
# Y = X * H  (in freq domain)
# We'll use positive-frequency FFT bins and mirror for IFFT reconstruction.
# -------------------------
# Create full-spectrum H (both + and - freqs) to multiply full FFT array
# Build H_full aligned with fft output ordering (freqs array from fftfreq)
omega_full = 2 * np.pi * fftfreq(N, d=1.0/fs)
H_lp_full = 1.0 / (1.0 + 1j * omega_full * RC)
H_hp_full = (1j * omega_full * RC) / (1.0 + 1j * omega_full * RC)

Y_lp_full = Xs * H_lp_full
Y_hp_full = Xs * H_hp_full

# Reconstruct outputs via inverse FFT (time domain)
y_lp_time = np.real(ifft(Y_lp_full))
y_hp_time = np.real(ifft(Y_hp_full))

# Do the same for sawtooth-driven outputs
Ylp_saw_full = Xsaw * H_lp_full
Yhp_saw_full = Xsaw * H_hp_full
y_lp_saw_time = np.real(ifft(Ylp_saw_full))
y_hp_saw_time = np.real(ifft(Yhp_saw_full))

# -------------------------
# Analytic partial-sum reconstruction (for comparison)
# -------------------------
def analytic_reconstruction_square(A, f0, t, n_terms):
    ks, Ck = square_analytic_coeffs(A, n_terms)
    xrec = np.zeros_like(t)
    for k, ck in zip(ks, Ck):
        xrec += ck * np.sin(2 * np.pi * k * f0 * t)
    return xrec

def analytic_reconstruction_saw(A, f0, t, n_terms):
    ns, Cn = sawtooth_analytic_coeffs(A, n_terms)
    xrec = np.zeros_like(t)
    for n, cn in zip(ns, Cn):
        xrec += cn * np.sin(2 * np.pi * n * f0 * t)
    return xrec

x_square_rec = analytic_reconstruction_square(A_in, f0, t, n_harmonics)
x_saw_rec = analytic_reconstruction_saw(A_in, f0, t, n_harmonics)

# -------------------------
# Plotting utilities
# -------------------------
def plot_time_signals(t, signals, labels, title, fname=None):
    plt.figure(figsize=(10, 4))
    for sig, label in zip(signals, labels):
        plt.plot(t * 1e3, sig, label=label, linewidth=1)
    plt.xlabel("Time (ms)")
    plt.ylabel("Amplitude (V)")
    plt.title(title)
    plt.xlim(0, min(2.0 / f0 * 1e3, t[-1]*1e3))  # show up to two periods in ms
    plt.legend()
    plt.grid(True)
    if fname and save_figs:
        plt.savefig(fname, dpi=200, bbox_inches='tight')
    plt.show()

def plot_spectrum(f, X, title, fmax=plot_fmax, fname=None):
    mag = np.abs(X)
    phase = np.angle(X)
    fig, ax = plt.subplots(2, 1, figsize=(10, 6), sharex=True,
                           gridspec_kw={'height_ratios':[3,1]})
    # Remove use_line_collection parameter
    ax[0].stem(f, mag, basefmt=" ", markerfmt=" ", label="|X(f)|")
    ax[0].set_ylabel("Magnitude")
    ax[0].set_xlim(0, fmax)
    ax[0].set_title(title)
    ax[0].grid(True)
    # Remove use_line_collection parameter
    ax[1].stem(f, np.unwrap(phase), basefmt=" ", markerfmt=" ", label="phase")
    ax[1].set_xlabel("Frequency (Hz)")
    ax[1].set_ylabel("Phase (rad)")
    ax[1].set_xlim(0, fmax)
    ax[1].grid(True)
    plt.tight_layout()
    if fname and save_figs:
        plt.savefig(fname, dpi=200, bbox_inches='tight')
    plt.show()

# Plot time domain: inputs and analytic reconstructions
plot_time_signals(t, [x_square, x_square_rec], ["Square (FFT)", f"Square analytic {n_harmonics} harmonics"],
                  "Square wave: time domain", fname="square_time.png")
plot_time_signals(t, [x_saw, x_saw_rec], ["Sawtooth (FFT)", f"Sawtooth analytic {n_harmonics} harmonics"],
                  "Sawtooth wave: time domain", fname="saw_time.png")

# Plot magnitude spectra (positive freqs)
# We will plot the single-sided magnitude (normalize by N)
X_pos_mag = np.abs(X_pos) / N
Xsaw_pos_mag = np.abs(Xsaw_pos) / N

plot_spectrum(f_pos, X_pos_mag, "Spectrum of Square-wave (single-sided, numeric FFT)", fmax=plot_fmax, fname="square_spectrum.png")
plot_spectrum(f_pos, Xsaw_pos_mag, "Spectrum of Sawtooth (single-sided, numeric FFT)", fmax=plot_fmax, fname="saw_spectrum.png")

# Plot H(jw) magnitude & phase for LP and HP
plot_spectrum(f_pos, H_lp, "RC Low-pass transfer function H_lp(jw) magnitude & phase", fmax=plot_fmax, fname="H_lp.png")
plot_spectrum(f_pos, H_hp, "RC High-pass transfer function H_hp(jw) magnitude & phase", fmax=plot_fmax, fname="H_hp.png")

# Plot Y = X*H magnitude & phase (square-driven)
Ylp_pos = fftshift(np.abs(Y_lp_full))  # for a different view; but we'll use positive side
# Use positive side
Ylp_pos_mag = np.abs(Y_lp_full)[pos_mask] / N
Yhp_pos_mag = np.abs(Y_hp_full)[pos_mask] / N

plot_spectrum(f_pos, X_pos * np.abs(H_lp), "Estimated |Y(f)| = |X(f)| * |H_lp(f)| (square input)", fmax=plot_fmax, fname="Y_est_square_lp.png")
plot_spectrum(f_pos, X_pos * np.abs(H_hp), "Estimated |Y(f)| = |X(f)| * |H_hp(f)| (square input)", fmax=plot_fmax, fname="Y_est_square_hp.png")

# Plot time reconstructions of outputs
plot_time_signals(t, [x_square, y_lp_time], ["Input square", "Output y_lp (reconstructed)"],
                  "Square input -> Low-pass output (time domain)", fname="square_to_lp_time.png")
plot_time_signals(t, [x_square, y_hp_time], ["Input square", "Output y_hp (reconstructed)"],
                  "Square input -> High-pass output (time domain)", fname="square_to_hp_time.png")

# Sawtooth-driven outputs
plot_time_signals(t, [x_saw, y_lp_saw_time], ["Input sawtooth", "Output y_lp (reconstructed)"],
                  "Sawtooth input -> Low-pass output (time domain)", fname="saw_to_lp_time.png")
plot_time_signals(t, [x_saw, y_hp_saw_time], ["Input sawtooth", "Output y_hp (reconstructed)"],
                  "Sawtooth input -> High-pass output (time domain)", fname="saw_to_hp_time.png")

# Save a few arrays for later analysis if desired (numpy .npz)
np.savez("freq_response_lab_outputs.npz",
         t=t, x_square=x_square, x_saw=x_saw,
         y_lp_time=y_lp_time, y_hp_time=y_hp_time,
         y_lp_saw_time=y_lp_saw_time, y_hp_saw_time=y_hp_saw_time,
         freqs=freqs, Xs=Xs, Xsaw=Xsaw, H_lp_full=H_lp_full, H_hp_full=H_hp_full)

print("All done. Plots shown and saved (if save_figs=True). Outputs saved to freq_response_lab_outputs.npz")
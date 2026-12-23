import numpy as np
import matplotlib.pyplot as plt
from matplotlib.widgets import Slider

# ------------------------------
# 1. Define discrete signals
# ------------------------------
# Time axes for x[n] and h[n]
n_x = np.arange(-7, 12)
n_h = np.arange(-7, 12)

# x[n]: 0.5 at n=0, 2 at n=1, 0 elsewhere
x = np.zeros_like(n_x, dtype=float)
x[n_x == 0] = 1
x[n_x == 1] = 1
x[n_x == 1] = 1
x[n_x == 1] = 1
x[n_x == 1] = 1
x[n_x == 1] = 1

# h[n]: 1 from n=0 to 2, 0 elsewhere
h = np.zeros_like(n_h, dtype=float)
h[(n_h >= 0) & (n_h <= 5)] = 1

# ------------------------------
# 2. Convolution manually
# ------------------------------
n_y = np.arange(n_x[0] + n_h[0], n_x[-1] + n_h[-1] + 1)
y = np.convolve(x, h)

# ------------------------------
# 3. Plot setup
# ------------------------------
fig, axs = plt.subplots(3, 1, figsize=(8, 8))
plt.subplots_adjust(bottom=0.25)

# x[n]
axs[0].stem(n_x, x)
axs[0].set_ylabel('x[n]')
axs[0].grid(True)
axs[0].set_title('Input x[n]')

# h[n] (original and shifted)
h_stem = axs[1].stem(n_h, h, linefmt='C0-', markerfmt='C0o', basefmt='k-', label='h[n]')
# Initialize shifted stem with dummy point (to avoid empty array error)
h_shift_stem = axs[1].stem([0], [0], linefmt='C1--', markerfmt='C1s', basefmt='k-', label='h[n₀ - n]')
axs[1].set_ylabel('h[n]')
axs[1].grid(True)
axs[1].set_title('Impulse Response (shifted)')
axs[1].legend()

# y[n]
axs[2].stem(n_y, y)
marker_line, = axs[2].plot([], [], 'ro', label='current y[n₀]')
axs[2].set_xlabel('n')
axs[2].set_ylabel('y[n]')
axs[2].grid(True)
axs[2].set_title('Convolution Output')
axs[2].legend()

# ------------------------------
# 4. Slider for n₀
# ------------------------------
ax_slider = plt.axes([0.15, 0.1, 0.7, 0.03])
slider = Slider(ax_slider, 'n₀', n_y[0], n_y[-1], valinit=n_y[0], valstep=1)

# ------------------------------
# 5. Update function
# ------------------------------
def update(val):
    n0 = int(slider.val)

    # Shifted & flipped h[n]: h[n0 - n]
    h_shifted = np.zeros_like(n_x, dtype=float)
    for i, n in enumerate(n_x):
        n_h_index = np.where(n_h == n0 - n)[0]
        if len(n_h_index) > 0:
            h_shifted[i] = h[n_h_index[0]]

    # Update shifted stem
    #axs[1].collections.clear()
    #axs[1].lines.clear()
    axs[1].stem(n_h, h, linefmt='C0-', markerfmt='C0o', basefmt='k-')
    axs[1].stem(n_x, h_shifted, linefmt='C1--', markerfmt='C1s', basefmt='k-')

    # Convolution sum at n0
    y_val = np.sum(x * h_shifted)

    # Update red marker on y[n]
    marker_line.set_data([n0], [y_val])

    fig.canvas.draw_idle()

slider.on_changed(update)

# Initialize
update(n_y[0])

plt.show()

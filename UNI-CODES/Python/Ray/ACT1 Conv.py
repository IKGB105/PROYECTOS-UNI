import numpy as np
import matplotlib.pyplot as plt

def symbolic_convolution(x, h, h_labels, a_value=1.0, show_plot=True):
    """
    Performs symbolic convolution between x and h, 
    prints the step-by-step process, and optionally plots y[n].
    """
    N = len(x)
    M = len(h)
    y_length = N + M - 1
    y_numeric = np.zeros(y_length, dtype=float)   # numerical values
    y_labels = ["0"] * y_length                   # symbolic expressions

    print(f"x[k] = {x}")
    print(f"h[k] = {h_labels}\n")
    print("----- Convolution Steps -----\n")

    # Reverse h for convolution
    h_flipped = h[::-1]
    h_flipped_labels = h_labels[::-1]

    for n in range(y_length):
        total = 0.0
        terms_str = []
        num_terms = []
        for k in range(N):
            if 0 <= n - k < M:
                mult = x[k] * h_flipped[n - k]
                if x[k] != 0 and h_flipped[n - k] != 0:
                    label = f"{x[k]}·{h_flipped_labels[n - k]}"
                    terms_str.append(label)
                    num_terms.append(mult)
                total += mult

        if terms_str:
            expr_str = " + ".join(terms_str)
            print(f"y[{n}] = {expr_str}")
            y_labels[n] = expr_str
        else:
            print(f"y[{n}] = 0")
            y_labels[n] = "0"

        y_numeric[n] = total

    print("\nResult y[n] =", y_numeric)

    # Plot if requested
    if show_plot:
        plot_convolution_result(y_numeric, y_labels)

    return y_numeric, y_labels


def plot_convolution_result(y_numeric, y_labels):
    """
    Plots the discrete convolution result with symbolic labels above stems.
    """
    n = np.arange(len(y_numeric))
    plt.figure(figsize=(14,5))
    plt.stem(n, y_numeric, basefmt=" ")
    plt.title("Discrete Convolution Result y[n]")
    plt.xlabel("n")
    plt.ylabel("y[n]")
    plt.grid(True, linestyle="--", alpha=0.5)

    # Add labels above each nonzero stem
    for i, (val, label) in enumerate(zip(y_numeric, y_labels)):
        if label != "0":
            plt.text(i, val + 0.02, label, rotation=90, ha='center', va='bottom', fontsize=8)

    plt.tight_layout()
    plt.show()


# ------------------------------
# EXAMPLE USAGE
# ------------------------------
x = [0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0]

h_labels = ["0","0","0","0","0","0","0","a⁰","a¹","a²","a³","a⁴","a⁵","a⁶","0","0","0","0","0","0"]
a = 0.8
h = [0,0,0,0,0,0,0, a**0, a**1, a**2, a**3, a**4, a**5, a**6, 0,0,0,0,0,0]

symbolic_convolution(x, h, h_labels, a_value=a)

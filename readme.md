# Programs used for online bipartite coloring

The following is a list of programs and text files which is used to analyze the upper bound and lower bound on the performance of randomized online bipartite coloring problem.

### Upper bound (Section 5)

* `src/ub.cpp`: Program to calculate $b'^{(L)}_m$ for $L = 1, 2, \dots, 11$
	* Usage: `./a.out <grade>` where $b'^{(L)}_m$ is calculated up to $m \leq 2 \cdot 2^{\mathrm{grade}} + 1$ (we used `./a.out 22`)
	* `src/ub-result.txt`: The values of $\gamma'$ and the corresponding factor on number of colors, listed up in the format `<L> <B> <gamma'> <colors>`.
* `src/ub-complete-bt.cpp`: Program to calculate the expected level of root for the complete binary tree of height $h$
	* `src/ub-complete-bt-result.txt`: The results for $1 \leq h \leq 10^4$

### Lower bound (Section 6)

* `src/lb1-enumerate.cpp`: Program to enumerate all state matrices that $\Delta_1 < \frac{125}{112}$ for potential $\phi_2$
* `src/lb1-enumerate-result.txt`: Result of `src/lb-enumerate.cpp`
* `src/lb1-check.cpp`: Compute the minimum possible potential increase with two phases (the input file is `src/lb1-enumerate-result.txt`)
* `src/lb1-check-result.txt`: Result of `src/lb1-check.cpp`, which lists the state matrices with minimum potential increase
* `src/lb2-*` (four files): The programs and results for decomposed potentials $\phi_A, \phi_B$
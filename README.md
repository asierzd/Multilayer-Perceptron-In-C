# Multilayer-Perceptron-In-C
This is my solution to a final practice that consisted in developing a Multilayer Perceptron (MLP) capable of performing a forward propagation given a set of inputs from the Programming Fundamentals subject. 

<p align="center">
  <img src="https://img.shields.io/github/license/asierzd/Multilayer-Perceptron-In-C?label=License&style=for-the-badge&color=yellow" href="https://opensource.org/license/gpl-3-0/"/>
  <img src="https://img.shields.io/github/languages/top/asierzd/Multilayer-Perceptron-In-C?style=for-the-badge&color=green"/>
</p>

## Characteristics

- Configuration file for setting number of layers, number of inputs, number of neurons per layer, matrix of weights per layer, and biases per layer.
- Input file, each row in the file specifies an input for execution.
- The activation function used is a slight variation of the sigmoid function with the scaling parameter $\lambda = 20$, the definition is the following: $f(x) = \frac{1}{1+e^{-20x}}$
- No fixed limit on the number of layers, inputs or neurons (memory is allocated dynamically).

## Compilation and execution

Build it with `make` (or `gcc -std=c11 -Wall -Wextra -O2 main.c -o main -lm`) and run `./main` from this directory, next to the `configuracion` and `entrada` files.

### Configuration file (`configuracion`)

Whitespace-separated values:

1. Number of layers.
2. Number of inputs of the network.
3. For each layer:
   - number of neurons `n`;
   - weight matrix of size `inputs x n`, row by row, where `inputs` is the number of network inputs for the first layer and the number of neurons of the previous layer for the rest;
   - threshold (bias) vector (`n` values).

Each neuron computes $f(\sum w \cdot x - \text{threshold})$.

### Input file (`entrada`)

One example per line, with as many values as network inputs.

The provided configuration is a 2-2-1 network that solves XOR. This is an example of a correct execution with the given values in the configuration and input files:

![ExecutionExample](./MultilayerPerceptronExecution.png)

## License
[GPL-3.0](https://www.gnu.org/licenses/gpl-3.0.html)

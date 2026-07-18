# Advanced C++ Derivative Pricer

An educational, object-oriented framework for financial derivative pricing. This repository implements standard and exotic option payoffs alongside multiple numerical evaluation engines using advanced C++ practices and software design patterns.

## 📊 Overview

This application acts as a modular derivative pricing suite. By segregating the payoff strategies, option profiles, and evaluation models into isolated components, the architecture ensures clean boundaries and easily extendable interfaces. 

### Key Features
* **Functor-based Payoff System:** Uses the Strategy Pattern to encapsulate standard and exotic payoff logic.
* **Decoupled Option Styles:** Supports path-independent and path-dependent options.
* **Polymorphic Pricing Engines:** Features Monte Carlo simulation for path-dependent derivatives and Binomial Trees for early-exercise capabilities.
* **Automated Factory Dispatch:** Integrates a stateless dispatcher that dynamically matches the correct numerical engine to the option type.

---

## 🛠️ Software Architecture

The system utilizes runtime polymorphism via compiler-generated virtual tables (`vtables`) to achieve seamless abstraction.

[ Payoff ] <-------- has-a -------- [ Option ]
  (Abstract Base)                    (Abstract Base)
    /    |    \                        /        \


    [Call]  [Put]  [Digital]        [AsianOption]  [AmericanOption]
|               |
(prices)        (prices)
v               v
[ PricingEngine ] <----- uses ---- [ SmartPricer ] (Automatic Factory)
(Abstract Base)
/

[MCEngine]  [BinomialEngine]


### File Structure & Design Metrics
The project spans **392 lines of code** distributed across 7 primary source files:

| File | Purpose |
| :--- | :--- |
| `main.cpp` | Orchestrates user input, setup, calculation dispatch, and object lifecycles. |
| `Payoff.h` | Implements the base abstract functor and 5 concrete payoff classes. |
| `Option.h` | Base option structure providing protected members like Time to Maturity ($T$) and Strike ($K$). |
| `AsianOption.h` | Models path-dependent options tracking arithmetic price paths. |
| `AmericanOption.h` | Models early-exercise derivatives evaluated via backward induction. |
| `Engines.h` | Contains core evaluation logic (Monte Carlo simulation & Binomial Trees). |
| `SmartPricer.h` | Implements a factory-like orchestration layer for automated engine selection. |

---

## ⚙️ Supported Models

### 1. Payoff Layer
* **Vanilla Call / Put:** Standard $\max(S - K, 0)$ and $\max(K - S, 0)$ formulas.
* **Digital Call:** Binary option paying $\$1$ if $S > K$.
* **Double Digital:** Range payout filtering spot price anomalies strictly within $K_{low} < S < K_{high}$.
* **Power Call:** Leveraged structures raising intrinsic value to an arbitrary exponent $(S - K)^p$.

### 2. Pricing Engine Layer
* **Monte Carlo Simulation (`MCEngine`):** Generates independent price paths using log-space Geometric Brownian Motion (GBM):
  $$S_{t+\Delta t} = S_t \exp\left[\left(r - \frac{\sigma^2}{2}\right)\Delta t + \sigma\sqrt{\Delta t}Z\right]$$
  where $Z \sim N(0,1)$. Calculates arithmetic means for path-dependent Asian payoff structures.
* **Binomial Tree Engine (`BinomialTreeEngine`):** Employs the Cox-Ross-Rubinstein (CRR) parameterization. Computes terminal asset vectors and dynamically loops backward. It captures optimal early-exercise actions unique to American options at every tree node:
  $$V = \max(\text{Intrinsic}, \text{Continuation})$$

---

## 💻 C++ Core Concepts Demonstrated

* **Runtime Polymorphism:** Leverages pure virtual methods (`virtual double operator() (...) const = 0;`) to process derived objects through base pointers.
* **RAII & Resource Management:** Features strict manual heap allocations using `new` and `delete` managed across deterministic destructors. Base classes mandate `virtual` destructors to avoid undefined memory leaks.
* **Encapsulation & Access Controls:** Implements `protected` member paradigms allowing child variants to read financial variables ($T, K$) while safely shielding internal states from global contexts.
* **Safe Type Casting:** Integrates explicit RTTI via `dynamic_cast` validation to verify downcasting safety within generic calculation loops.

---

## 🚀 Getting Started

### Prerequisites
* A modern C++ compiler supporting **C++11** or higher (e.g., `g++`, `clang++`, or MSVC).

### Compilation
Compile all components using your terminal environment:
```bash
g++ -std=c++11 main.cpp -o derivative_pricer

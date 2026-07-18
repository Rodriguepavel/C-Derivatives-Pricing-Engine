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


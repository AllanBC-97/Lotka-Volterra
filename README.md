# Modelo de Lotka-Volterra com RK4 e Análise de Sensibilidade OAT

## Descrição

Este simples exercício consiste em uma implementação computacional do modelo de **Lotka-Volterra**, também conhecido como modelo Presa-Predador.

O modelo é constituído por duas equações diferenciais ordinárias (EDOs) acopladas, que descrevem a dinâmica de interação entre duas populações: presas e predadores.

O objetivo principal deste exercício foi implementar o método numérico **Runge-Kutta de quarta ordem (RK4)** para solucionar o sistema de EDOs e desenvolver uma análise de sensibilidade local utilizando a abordagem **One-at-a-Time (OAT)**.

## Modelo matemático

O modelo de Lotka-Volterra é representado pelo seguinte sistema de equações diferenciais:

$$
\frac{dx}{dt} = \alpha x - \beta xy
$$

$$
\frac{dy}{dt} = \delta xy - \gamma y
$$

Em que:

$x$: população de presas;

$y$: população de predadores;

$\alpha$: taxa de crescimento das presas;

$\beta$: taxa de predação;

$\delta$: taxa de crescimento dos predadores associada à disponibilidade de presas;

$\gamma$: taxa de mortalidade dos predadores.

## Método numérico: Runge-Kutta de quarta ordem (RK4)

Para obter a solução numérica do sistema, foi implementado o método de Runge-Kutta de quarta ordem (RK4).

O método aproxima a solução das equações diferenciais ao longo de um intervalo de tempo, utilizando quatro avaliações da função de derivadas em cada passo de integração.

Essa abordagem permite obter uma aproximação numérica da evolução das populações de presas e predadores ao longo do tempo.

## Análise de sensibilidade: One-at-a-Time (OAT)

Foi implementada uma análise de sensibilidade local utilizando a abordagem One-at-a-Time (OAT).

O procedimento consiste em perturbar individualmente cada parâmetro do modelo, mantendo os demais fixos em seus respectivos valores de baseline.

Dessa maneira, é possível observar como as alterações individuais nos parâmetros influenciam a resposta do sistema.

A análise permite identificar quais parâmetros apresentam maior influência sobre o comportamento do modelo, fornecendo informações úteis para compreender a dinâmica do sistema e orientar possíveis etapas de calibração.

## Visualização dos resultados

Para facilitar a interpretação dos resultados, foi utilizada a biblioteca **Matplotlib**, da linguagem Python, para gerar gráficos da dinâmica populacional e dos resultados da análise de sensibilidade.




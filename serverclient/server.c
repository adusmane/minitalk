/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 12:30:47 by cdusmane          #+#    #+#             */
/*   Updated: 2025/02/06 06:53:48 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
Acest program implementează un server care primește un mesaj bit cu bit de la
 un client folosind semnalele UNIX (SIGUSR1 și SIGUSR2). Fiecare semnal 
 transmis de client reprezintă un bit, iar serverul reconstruiește caracterul 
 complet pe măsură ce primește acești biți. Haide să explicăm fiecare parte 
 a programului în detaliu.

1. Variabila globală g_lobalvariable

Scopul: Aceasta este o variabilă globală de tipchar care va stoca un caracter 
complet (format din 8 biți) pe măsură ce sunt primite semnalele. 
Este "static", ceea ce înseamnă că este vizibilă doar în acest fișier, 
nu și în alte fișiere care includ acest header.
2. Funcția handle_signal
Explicație detaliată a funcției:
handle_signal este fct care va fi apelată de fiecare dată când serverul 
primește un semnal (de la client).
Parametru:
semnal: Este semnalul primit de la client. Poate fi fieSIGUSR1 sau fieSIGUSR2.
Variabila statică numaratorbit:

Este folosită pentru a număra câți biți au fost deja primiți pentru un 
caracter. De fiecare dată când primește un semnal, această variabilă crește.
numaratorbit pornește de la 0 și ajunge la 7 pentru a reprezenta toți cei 
8 biți ai unui caracter.
Încărcarea valorii bitului:

if (semnal == SIGUSR1): Dacă semnalul este SIGUSR1, înseamnă că bitul curent 
este 0. De aceea, folosim operația &= ~(1 << (7 - numaratorbit)) pentru a seta 
bitul corespunzător la 0 în variabila globală g_lobalvariable. Această operație 
face un "shift" la stânga și setează bitul respectiv la 0.
else if (semnal == SIGUSR2): Dacă semnalul este SIGUSR2, înseamnă că bitul 
curent este 1. Operația |= (1 << (7 - numaratorbit)) face un "shift" la stânga 
și setează bitul respectiv la 1.
Creșterea contorului numaratorbit:
După ce un semnal este procesat, numaratorbit este incrementat. Aceasta ajută 
la identificarea poziției bitului curent (de la 0 la 7) în cadrul caracterului.
Când se formează un caracter complet (8 biți):

if (numaratorbit == 8): Când numărul de biți primiți ajunge la 8 (un caracter 
complet), se scrie caracterul la ieșirea standard folosind 
write(1, &g_lobalvariable, 1). Aici:
1 este descriptorul fișierului pentru ieșirea standard (stdout).
&g_lobalvariable este adresa variabilei care conține caracterul complet.
1 înseamnă că dorim să scriem 1 caracter (un byte).
După ce caracterul este afișat, numaratorbit este resetat la 0, 
iar g_lobalvariable este resetată pentru a stoca următorul caracter.
3. Funcția main
Explicație detaliată a funcției main:
Afișarea PID-ului serverului:

printf("Server PID: %d\n", getpid());: Afișează PID-ul serverului pentru 
a permite clientului să știe ce PID să folosească pentru a trimite semnale. 
getpid() returnează PID-ul procesului curent (al serverului).
Configurarea handler-ului de semnale (sigaction):

struct sigaction sa;: Creează o structură pentru a configura comportamentul 
semnalelor.
sa.sa_handler = handle_signal;: Setează funcția handle_signal ca handler pentru 
semnalele SIGUSR1 și SIGUSR2. Acesta va fi apelată fiecare dată când un 
semnal este primit.
sigemptyset(&sa.sa_mask);: Curăță setul de semnale care vor fi blocate în 
timpul manipulării semnalului. Nu vrem ca semnalele să fie blocate în acest caz.
sa.sa_flags = SA_SIGINFO;: Setează flag-ul SA_SIGINFO pentru a permite 
transmiterea informațiilor suplimentare despre semnal. Totuși, în acest 
caz, nu sunt necesare informații suplimentare.
Înregistrarea handler-ului pentru semnalele SIGUSR1 și SIGUSR2:

sigaction(SIGUSR1, &sa, NULL);: Înregistrează handler-ul handle_signal 
pentru semnalul SIGUSR1.
sigaction(SIGUSR2, &sa, NULL);: Înregistrează handler-ul handle_signal 
pentru semnalul SIGUSR2.
Așteptarea semnalelor:
while (1) { pause(); }: Serverul intră într-un ciclu infinit și așteaptă 
semnale. 
Funcția pause() face ca programul să aștepte până când un semnal este primit. 
Când un semnal este primit, funcția handle_signal va fi apelată pentru a-l 
procesa.
Cum funcționează întregul program?
Lansarea serverului: Serverul este lansat și afișează PID-ul său.
Așteptarea semnalelor: Serverul intră într-un loop unde așteaptă semnale.
Primirea unui semnal:
Când serverul primește un semnal SIGUSR1 sau SIGUSR2, funcția handle_signal îl 
procesează.
Semnalul reprezintă un bit dintr-un caracter. Dacă semnalul este SIGUSR1, 
bitul respectiv este 0. Dacă semnalul este SIGUSR2, bitul este 1.
Reconstituirea unui caracter: Pe măsură ce serverul primește semnalele, el 
reconstruiește caracterul pe care clientul îl trimite, bit cu bit.
Afișarea caracterului complet: Când 8 biți au fost primiți (un caracter 
complet), 
serverul scrie caracterul la ieșirea standard.
Procesul continuă: Serverul continuă să primească semnale și să reconstruiască 
și să afișeze caractere până când programul este oprit.
Concluzie
Acest program implementează un server care poate primi și interpreta semnale 
UNIX pentru a reconstrui un mesaj binar trimis de un client. Fiecare semnal 
(SIGUSR1 sau SIGUSR2) reprezintă un bit, iar serverul reconstituie caracterele 
și le afișează pe măsură ce primește biții.

*/

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static char	g_lobalvariable = 0;
		// Global variable to store the received character

// Signal handler for receiving bits from the client
void	handle_signal(int signal)
{
	static int	bitcounter = 0;

	if (signal == SIGUSR1)
		g_lobalvariable &= ~(1 << (7 - bitcounter));
	else if (signal == SIGUSR2)
		g_lobalvariable |= (1 << (7 - bitcounter));
	bitcounter++;
	if (bitcounter == 8)
	{
		write(1, &g_lobalvariable, 1);
		bitcounter = 0;
		g_lobalvariable = 0;
	}
}

int	main(void)
{
	struct sigaction	sa;

	printf("Server PID: %d\n", getpid());
	sa.sa_handler = handle_signal;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
	{
		pause();
	}
	return (0);
}

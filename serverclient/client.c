/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/03 12:31:48 by cdusmane          #+#    #+#             */
/*   Updated: 2025/02/06 06:53:24 by cdusmane         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/*
Acest program baga o formă de comunicare între procese folosindsemnale. 
Fiecare bit al unui mesaj este trimis serverului, iar la server, 
semnalele sunt interpretate pentru a reconstrui mesajul original.
signal.h se foloseste pt semnale unix si pt fct kill.
1.Functia send_bit()
Scopul Trimite un singur bit la server folosind semnalele fieSIGUSR1 sau 
fieSIGUSR2.
Detalii:
pid e PID-ul serverului la care se trimite semnalul.
bitul: Dacă este 0, se trimite fieSIGUSR1; dacă este 1, se trimite fieSIGUSR2. 
Astfel, fiecare semnal reprezintă un bit (0 sau 1).
kill(pid, fieSIGUSR1): Trimite semnalul fieSIGUSR1 procesului serverului.
kill(pid, fieSIGUSR2): Trimite semnalul fieSIGUSR2 procesului serverului.
usleep(100): Introduce o pauză scurtă pentru a preveni trimiterea semnalelor 
prea rapid, pentru a nu satura serverul sau a permite procesului server 
să proceseze semnalele.
2. Functia send_message()
Scopul: Trimisul unui mesaj caracter cu caracter, fiecare caracter fiind 
trimis bit cu bit.
Detalii:
mesajtrimis: Este mesajul care va fi trimis procesului server.
d = *mesajtrimis: Obține caracterul curent din mesaj.
a = 7: Inițial, se setează a la 7, deoarece un caracter ocupă 8 biți 
(de la 0 la 7).
d >> a: Realizează un shift la dreapta al caracterului pentru a extrage 
fiecare bit. De exemplu, pentru un caracter d, d >> 7 extrage primul bit, 
iar d >> 6 extrage al doilea bit și așa mai departe.
send_bit(pid, (d >> a) & 1): Trimiterea fiecărui bit la server prin 
semnalul corespunzător (0 sau 1). Se folosește & 1 pentru a extrage 
valoarea bitului de pe poziția curentă.
mesajtrimis++: Avansează la următorul caracter din mesaj.
După ce toate caracterele au fost trimise, se trimit 8 biți de 0 
(pentru a semnaliza sfârșitul mesajului), deoarece semnalul serverului 
se bazează pe semnalele de tipul "0" pentru a marca finalul mesajului.
Funcția main()
Scopul: Acesta este punctul de intrare al aplicației (funcția principală). 
Aici se gestionează argumentele de linie de comandă și se trimite mesajul la 
server.
Detalii:
argc: Contorul de argumente din linia de comandă. Trebuie să fie 3: 
numele programului, PID-ul serverului și mesajul.
argv: Tablica de argumente din linia de comandă. argv[1] este PID-ul 
serverului, iar argv[2] este mesajul care trebuie trimis.
pidaluiserver = atoi(argv[1]): Convertește PID-ul serverului dintr-un șir 
de caractere într-un număr întreg.
mesajtrimis = argv[2]: Preia mesajul care va fi trimis de la client.
send_message(pidaluiserver, mesajtrimis): Trimite mesajul la server prin 
semnale.
printf("Message sent to server.\n"): Afișează un mesaj confirmând că 
mesajul a fost trimis.

Cum funcționează programul?
Inițializare: Clientul este lansat din linia de comandă cu două argumente:

PID-ul serverului (care este deja în execuție).
Mesajul pe care dorește să-l trimită.
Transmiterea mesajului:

Fiecare caracter din mesaj este transformat într-un număr binar.
Fiecare bit din caracter este trimis la server prin semnalul corespunzător 
(fieSIGUSR1 pentru 0, fieSIGUSR2 pentru 1).
La finalul mesajului, se trimit 8 biți de valoare 0 pentru a semnala încheierea 
transmisiei.
Confirmare: După ce mesajul a fost trimis, clientul afișează un mesaj de 
confirmare (Message sent to server.).

Explicație suplimentară despre semnale:
fieSIGUSR1 și firSIGUSR2: Sunt semnale definite de utilizator în UNIX, care sunt 
folosite aici pentru a reprezenta valorile binare 0 și 1.
kill(): Această funcție trimite semnale între procese. În acest caz, trimite 
semnalele fieSIGUSR1 sau firSIGUSR2 la server.

*/
// Function to send a bit to the server (either SIGUSR1 or SIGUSR2)

void	send_bit(int pid, int bit)
{
	if (bit == 0)
		kill(pid, SIGUSR1);
	else
		kill(pid, SIGUSR2);
	usleep(60);
}

// Function to send a message (string) to the server
void	send_message(int pid, const char *sentmessage)
{
	int				a;
	unsigned char	d;

	while (*sentmessage)
	{
		d = *sentmessage;
		a = 7;
		while (a >= 0)
		{
			send_bit(pid, (d >> a) & 1);
			a--;
		}
		sentmessage++;
	}
	a = 7;
	while (a >= 0)
	{
		send_bit(pid, 0);
		a--;
	}
}

// Main function to handle the client logic
int	main(int argc, char **argv)
{
	int			pidfromserver;
	const char	*sentmessage;

	if (argc != 3)
	{
		fprintf(stderr, "Usage: %s <pidfromserver> <sentmessage>\n", argv[0]);
		return (1);
	}
	pidfromserver = atoi(argv[1]);
	sentmessage = argv[2];
	send_message(pidfromserver, sentmessage);
	send_message(pidfromserver, "\n");
	printf("Message sent to server.\n");
	return (0);
}

# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: cdusmane <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/03 15:45:45 by cdusmane          #+#    #+#              #
#    Updated: 2025/02/06 06:54:58 by cdusmane         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#/*
#un fișier folosit în proiectele de programare pentru a automatiza procesul 
#de compilare. 
#Makefile-ul definește reguli pentru compilarea și construirea executabilelor, 
#curățarea fișierelor generate și alte acțiuni importante în gestionarea unui 
#proiect C. 

#1. Definirea variabilelor
#CC = gcc: Setează variabila CC care definește compilatorul. În acest caz, 
#se folosește gcc (GNU Compiler Collection) pentru compilarea fișierelor sursă.

#CFLAGS = -Wall -Wextra -Werror: Setează variabila CFLAGS, care definește 
#opțiunile de compilare. Aceste opț sunt folosite pentru a specifica 
#avertismentele și erorile care trebuie tratate:

#-Wall: Activează o serie de avertismente utile pentru a detecta erori 
#comune sau potențiale probleme în codul sursă.
#-Wextra: Activează avertismente suplimentare, care pot ajuta la identificarea 
#unor probleme mai subtile din cod.
#-Werror: Face ca toate avertismentele să fie tratate ca erori, forțând 
#compilatorul să oprească compilarea dacă există avertismente.
#NAME_SERVER = server și NAME_CLIENT = client: Aceste variabile definesc 
#numele executabilelor care vor fi generate la final. Variabila NAME_SERVER 
#va fi folosită pentru a numi executabilul serverului, iar NAME_CLIENT pentru 
#client.

#2. Regula all
#all este ținta principală (default target) a Makefile-ului. Aceasta este ținta 
#care va fi apelată atunci când rulezi comanda make fără argumente.
#Regula all spune că trebuie să fie construite atât $(NAME_SERVER) (executabilul 
#serverului), cât și $(NAME_CLIENT) (executabilul clientului). Adică, când rulezi 
#make, se va compila și executabilul serverului și cel al clientului.
#3. Regula pentru server

#$(NAME_SERVER): ../server.c: Acesta este un target care spune că executabilul 
#$(NAME_SERVER) depinde de fișierul sursă ../server.c. Cu alte cuvinte, 
#$(NAME_SERVER) va fi reconstruit de fiecare dată când fișierul sursă 
#../server.c este modificat.

#$(CC) $(CFLAGS) ../server.c -o $(NAME_SERVER): Comanda care se va executa 
#pentru a construi serverul. Se va folosi gcc (definit în variabila CC) pentru 
#a compila fișierul sursă ../server.c cu opțiunile de compilare din CFLAGS și 
#se va crea executabilul cu numele definit în NAME_SERVER (adică server).

#$(NAME_CLIENT): ../client.c: Similar cu regula pentru server, această regulă 
#spune că executabilul clientului depinde de fișierul sursă src/client.c. Dacă 
#fișierul sursă este modificat, executabilul clientului va fi reconstruit.

#$(CC) $(CFLAGS) ../client.c -o $(NAME_CLIENT): Comanda care va compila fișierul 
#sursă ../client.c și va crea executabilul cu numele definit în NAME_CLIENT 
#(adică client).

#clean este o regulă care îndepărtează fișierele generate (executabilele server 
#și client).

#Comanda rm -f $(NAME_SERVER) $(NAME_CLIENT) va șterge fișierele executabile generate 
#(adică server și client), folosind comanda rm (remove). Opțiunea -f forțează 
#ștergerea fișierelor fără a solicita confirmare.

#Aceasta este utilă atunci când vrei să ștergi fișierele generate și să le 
#recompili de la zero.

#6. Regula fclean
#fclean este o regulă care extinde regula clean (o face să fie apelată automat). 
#Aceasta șterge fișierele generate, dar este folosită mai ales când vrei să elimini 
#și fișierele suplimentare de compilare (dacă ar exista).
#În acest Makefile, fclean se referă doar la clean, ceea ce înseamnă că practic 
#face aceleași lucruri: șterge executabilele server și client.

#7. Regula re

#re este o regulă care reconstruiește complet proiectul.
#Aceasta depinde de fclean și all, ceea ce înseamnă că:
#Se va executa mai întâi regula fclean (pentru a șterge fișierele generate).
#După aceea, se va executa all, care va reconstrui server și client.
#Prin urmare, comanda make re va șterge executabilele și le va recompila de la zero.
#Cum funcționează acest Makefile?
#make: Rulând această comandă, se vor construi executabilele server și client dacă 
#fișierele sursă au fost modificate.
#make clean: Va șterge fișierele executabile deja construite (server și client).
#make fclean: Aceasta va face același lucru ca și make clean.
#make re: Va șterge fișierele executabile și le va reconstrui de la zero.

#Concluzie:
#Acest Makefile este configurat pentru a compila două programe (server și client) 
#din fișierele sursă corespunzătoare, cu opțiuni de compilare care includ avertismente 
#și tratamente pentru erori. Include și comenzi pentru a curăța fișierele intermediare 
#și pentru a reconstrui complet proiectul.

#/*


CC = gcc
CFLAGS = -Wall -Wextra -Werror
NAME_SERVER = server
NAME_CLIENT = client

all: $(NAME_SERVER) $(NAME_CLIENT)

$(NAME_SERVER): serverclient/server.c
	$(CC) $(CFLAGS) serverclient/server.c -o $(NAME_SERVER)

$(NAME_CLIENT): serverclient/client.c
	$(CC) $(CFLAGS) serverclient/client.c -o $(NAME_CLIENT)

clean:
	rm -f $(NAME_SERVER) $(NAME_CLIENT)

fclean: clean

re: fclean all


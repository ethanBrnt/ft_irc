# ft_irc — Serveur IRC Multi-Clients en C++98

Serveur **Internet Relay Chat (IRC)** développé en **C++98**, capable de gérer simultanément de multiples connexions clientes sans blocage et compatible avec les clients standards (Irssi, WeeChat).

### Architecture réseau
- **Multiplexage d'E/S :** boucle événementielle unique reposant sur `poll()` avec sockets non bloquantes (`fcntl` / `O_NONBLOCK`), garantissant la réactivité du serveur même en cas d'envois fragmentés.
- **Protocole & Commandes :** authentification (`PASS`, `NICK`, `USER`), gestion des salons (`JOIN`, `PART`, `TOPIC`, `NAMES`, `LIST`), messagerie privée et canal (`PRIVMSG`, `NOTICE`).
- **Administration des salons :** gestion des privilèges opérateurs (`KICK`, `INVITE`, `MODE` : `+i`, `+t`, `+k`, `+o`, `+l`).

### Compilation & Lancement

```bash
make
./ircserv <port> <password>
```

### Stack
<kbd>C++98</kbd> <kbd>Sockets TCP/IP</kbd> <kbd>poll()</kbd> <kbd>RFC 1459 / 2812</kbd> <kbd>Makefile</kbd>

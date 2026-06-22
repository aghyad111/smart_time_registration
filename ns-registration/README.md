# NS Registration Form

Een werknemersregistratieformulier in de huisstijl van NS (geel/navy), gebouwd
als aanvulling op het [Smart Time Registration](https://github.com/aghyad111/smart_time_registration)
project. Met dit formulier koppel je een nieuwe medewerker (naam, e-mail,
afdeling) aan een RFID-tag die vervolgens gebruikt wordt om in/uit te checken.

## Stack

- **Front-end:** statische HTML/CSS/JS, geen framework
- **Back-end:** PHP (`mysqli`) achter Apache
- **Database:** MariaDB

## Velden

| Veld          | Verplicht | Tabel       |
|---------------|-----------|-------------|
| Naam          | Ja        | `users`     |
| E-mailadres   | Ja        | `users`     |
| Afdeling      | Nee       | `users`     |
| RFID UID      | Ja        | `rfid_tags` |

## Lokaal draaien

```bash
cp .env.example .env
docker compose up -d --build
```

De app is daarna beschikbaar op http://localhost:8080.

Het databaseschema in `database/schema.sql` wordt automatisch ingeladen bij
de eerste start van de `mariadb`-container.

## Projectstructuur

```
public/             # document root (Apache)
  index.html         # registratieformulier (NS-thema)
  style.css
  script.js
  register.php        # verwerkt de inzending, schrijft naar de database
database/
  schema.sql           # users + rfid_tags tabellen
docker/php/Dockerfile   # PHP 8.1 + mysqli
docker-compose.yml
```

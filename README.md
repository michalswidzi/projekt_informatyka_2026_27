# [Projekt informatyka]

# Projekt informatyka – Arkanoid

**Autor:** Michał Świdzicki (204006)  
**Przedmiot:** Laboratorium informatyki  
**Rok akademicki:** 2026/2027

## Opis projektu

Gra Arkanoid napisana w języku C++ z wykorzystaniem biblioteki SFML 3.
Celem gry jest odbijanie piłki za pomocą paletki i zniszczenie wszystkich
bloków na planszy.

## Instrukcja uruchomienia

1. Otwórz projekt w Visual Studio.
2. Skompiluj i uruchom program.
3. W menu głównym wybierz opcję „Nowa gra”.

## Sterowanie

| Klawisz | Funkcja |
| --- | --- |
| ↑ / ↓ | Poruszanie się po menu |
| Enter | Zatwierdzenie wyboru |
| ← / → lub A / D | Sterowanie paletką |
| R | Ponowne rozpoczęcie gry po przegranej |
| F5 | Zapis aktualnego postępu gry |
| Esc | Powrót do menu głównego |

## Zasady gry

- Celem gry jest zniszczenie wszystkich bloków na planszy.
- Bloki posiadają różną liczbę punktów życia:
  - Czerwone – 1 punkt życia.
  - Żółte – 2 punkty życia.
  - Niebieskie – 3 punkty życia.
- Po utracie piłki pojawia się komunikat **GAME OVER**.
- Postęp gry zapisywany jest do pliku `zapis.txt` po naciśnięciu `F5`.
- Aby wznowić zapisaną rozgrywkę, należy wybrać opcję „Wczytaj grę”.
- Aby zamknąć program, należy wybrać opcję „Wyjście”.

## Zrealizowane funkcjonalności

- Sterowanie paletką za pomocą klawiatury.
- Ruch piłki i mechanizm wykrywania kolizji.
- Bloki o różnych kolorach i punktach życia.
- Generowanie planszy z blokami.
- Menu główne i zarządzanie stanami gry.
- Obsługa przegranej i restartu rozgrywki.
- Zapisywanie i wczytywanie postępu gry.
- Wykorzystanie klas, struktur danych i dziedziczenia.
- Obsługa zakończenia programu.

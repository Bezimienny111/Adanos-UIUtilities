# UIUtilities 0.1.2

[Polski](#polski) · [English](#english)

## Polski

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

[**🐞 Zgłoś błąd na Discordzie**](https://discord.gg/hP2g4MQS5T) · Podaj nazwę wtyczki i numery wersji gry, Core oraz wtyczki. Opisz, jak odtworzyć problem.

W **F6** kliknij **Auto**, **PL** lub **EN** w nagłówku dowolnej zakładki. Core 0.1.21 od razu zmieni język wtyczek i zapisze wybór w `AdanosCore.ini`. Tryb Auto korzysta z języka tekstów gry.

UIUtilities pokazuje na ekranie aktualne i maksymalne zdrowie, wytrzymałość oraz manę bohatera. Na górnym pasku wskazanej postaci pokazuje także jej bieżące i maksymalne HP. Liczby mają jasny kolor i ciemny obrys, np. **237 / 300**. Do działania wystarczy Adanos 1.3.1 (1e5bb572) x64, Core 0.1.16 z obsługiwanym ReShade oraz Microsoft Visual C++ 2015–2022 x64. Wtyczka działa samodzielnie obok Core, także bez ExperienceBar, Locatora i indeksu świata.

## Instalacja i ustawienia

1. Przy zamkniętej grze rozpakuj Core i paczkę UIUtilities do folderu z `adanos.exe`. Sprawdź obecność `AdanosPlugins/UIUtilities.dll`.
2. Uruchom grę i otwórz **F6 → UI**. Kliknij wiersz lub użyj kółka myszy, by wybrać tryb osobno dla każdego paska. Esc zamyka menu. Ustawienia zapisują się w `UIUtilities.ini` przy EXE. Plik `.ini.example` pokazuje wartości domyślne.
3. **Układ pasków w grze** dopasowuje położenie napisów do istniejącego HUD. Wybierz **Poziomy** dla trzech pasków w jednym rzędzie u dołu (domyślnie) lub **Pionowy** dla grupy w prawym dolnym rogu. Przy pionowym układzie tryb „Nad” pokazuje podpisane wartości nad całą grupą, żeby zachować widoczność sąsiednich pasków.

| Klucz w sekcji [Main] | Znaczenie |
|---|---|
| Enabled | 1 włącza moduł, 0 wyłącza |
| Health, Endurance, Mana | 0 ukrywa, 1 pokazuje w środku (domyślnie), 2 nad paskiem |
| Stacked | 0 dla pasków poziomych, 1 dla pionowej grupy |
| NpcHealth | 1 pokazuje HP wskazanej postaci (domyślnie), 0 ukrywa |

Wtyczka wyświetla liczby na podstawie danych postaci. Przy włączonej opcji **HP wskazanej postaci** Core sprawdza wartości co około 25 ms podczas gry. Przy samych paskach bohatera odstęp wynosi około 75 ms. Wykryte menu, ładowanie, pauza, F6 i ItemMapa ukrywają liczby. Wyłączenie ikon klawiszem Y nie wpływa na UIUtilities. W razie problemów sprawdź wpis `UIUtilities | OK API 1` w `AdanosPlugins.log`. Aby wyłączyć moduł poza grą, przy zamkniętej grze dopisz `.off` do nazwy DLL.

## Ograniczenia i sprawdzenie w grze

Współrzędne odpowiadają dwóm zbadanym wariantom `G3.gui.res` przy standardowej skali interfejsu. Niestandardowa skala, zmiany HUD przez mody lub inna szerokość obszaru interfejsu mogą przesunąć napisy. Podczas płynnego zanikania HUD tekst może pozostać widoczny. Moduł nie zmienia położenia natywnych pasków ani zasobów gry.

Wskaż NPC, zmień cel i spójrz na pusty teren. Liczba powinna zmienić się wraz z celem i zniknąć po utracie wskazania. W walce sprawdź spadek HP oraz położenie napisu na pasku. Porównaj liczby z kartą bohatera. Sprawdź utratę i odzyskanie HP, sprint, rzucenie zaklęcia i zmianę maksymalnej wartości. Zmień tryb jednego paska, otwórz F7, wyłącz Locator, wczytaj inny zapis i sprawdź powrót liczb. Odczyt i dopasowanie na żywo wymagają potwierdzenia.

## Budowanie

MSVC 2022 x64, Windows SDK i SDK z Adanos Core 0.1.21. W PowerShell uruchom `.\build.ps1` dla kompilacji i testów albo `.\release.ps1` dla wydania ZIP. Oba skrypty przyjmują parametr `-Sdk`, domyślnie `..\Adanos-Core\sdk`. Testy offline obejmują położenie HP celu, ukrywanie nieprawidłowych wartości i 27 kombinacji napisów na każdym z dwóch układów i pięciu rozdzielczości.

[**← Wróć do centrum pobierania**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#polski)

## English

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

[**🐞 Report a bug on Discord**](https://discord.gg/hP2g4MQS5T) · Include your Adanos and Core versions, the plugin name and version, and steps to reproduce the issue.

Close the game. Install [Adanos Core 0.1.23](https://github.com/Bezimienny111/Adanos-Core) with compatible ReShade on Adanos 1.3.1 (1e5bb572), Windows x64. Keep any existing ReShade files. Place `AdanosPlugins/UIUtilities.dll` in the folder containing `adanos.exe` and start the game normally. F6 saves changes to `UIUtilities.ini` beside the executable.

In **F6**, click **Auto**, **PL** or **EN** at the top of any tab. Core switches the plugin language immediately and saves your choice in `AdanosCore.ini`. Auto follows the game text language.

In **F6 → UI**, set health, stamina and mana to **Off**, **Inside** or **Above**. Choose **Horizontal** for bars in a row or **Vertical** for the stack in the lower right. This moves the numbers while keeping the game's bars in place.

Enable **Target HP** to see current and maximum health on the selected NPC's bar. Switch targets and look away to check that the numbers update and disappear. Loading screens, pauses and plugin panels hide the readouts. VobLocator and ExperienceBar are optional.

To disable the plugin, close the game and append `.off` to the DLL name. For a source build, place the Adanos-Core repository beside this project and run `.\build.ps1` with Visual Studio 2022 x64 C++ tools and the Windows SDK installed.

[**← Back to the download center**](https://github.com/Bezimienny111/Adanos-Core/blob/main/DOWNLOADS.md#english)

## Licencja / License

Własny kod projektu udostępniamy na [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-UIUtilities/blob/main/LICENSE). [Kod źródłowy](https://github.com/Bezimienny111/Adanos-UIUtilities) jest dostępny na GitHubie. Wybierz tag zgodny z numerem wydania.

Original project code is licensed under the [Mozilla Public License 2.0](https://github.com/Bezimienny111/Adanos-UIUtilities/blob/main/LICENSE). Get the [source code](https://github.com/Bezimienny111/Adanos-UIUtilities) from the tag matching your release.

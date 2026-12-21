# Gra-ewolucyjna

Projektem jest edukacyjna gra komputerowa oparta na symulacji ewolucji organizmów poprzez kontrolę oraz projektowanie środowiska. 
Celem gry będzie tworzenie planszy w celu doprowadzenia organizmów do zadanych parametrów ewolucyjnych.
Gra będzie opierała się na przechodzeniu poziomów, jednak z potencjalnymi możliwościami gry losowej oraz własnego tworzenia poziomów.

Podstawowy styl programowania będzie obiektowy.

__________________________________________________________________________________________________________________________
Rejestr użycia LLM:

ChatGPT   ||||   utworzenie plików .yml         ||||  Weryfikacja manualna i wprowadzenie korekt

ChatGPT   ||||   algorytm bazowy pathfinding    ||||  Weryfikacja manualna, plikiem testowym i wprowadzenie korekt

Gemini |||| project/include/controller.hpp, project/src/controller.cpp, project/test/test_controllertests.cpp |||| wygenerowano klasy sterowania organizmem i testy jednostkowe; zweryfikowano kompilację i testy lokalnie

Gemini |||| project/include/simulation.hpp, project/src/simulation.cpp, project/test/test_simulationtests.cpp |||| wygenerowano klase Symulacja laczaca sterowanie, plansze i algorytm genetyczny oraz testy integracyjne; zweryfikowano lokalnie

Copilot Fusion |||| Commit 2f19c6a (przebudowa logiki programu, dodanie zapisu do plików i dni w symulacji) |||| weryfikacja plikiem testowym, osobnym agentem AI, poprzez nadzór pracy oraz czytając fragmenty kodu

Gemini |||| project/src/setboard.cpp, project/src/displayresult.cpp, project/test/test_gamestates.cpp |||| pomoc przy inicjalizacji planszy z zachowaniem niezmiennikow, obliczaniu statystyk euklidesowych populacji oraz testach integracyjnych

Gemini |||| project/include/mainwindow.hpp, project/src/mainwindow.cpp |||| implementacja widoku mapy QGraphicsView z pan/zoom oraz maszyny stanow QStackedWidget w Qt6

Gemini |||| project/include/mainwindow.hpp, project/src/mainwindow.cpp |||| dodanie listy poziomow w Menu, pol cech w kreatorze oraz interaktywnego edytora kafelkow BoardEditorView
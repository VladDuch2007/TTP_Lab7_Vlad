# Запуск лабораторної №7 у Visual Studio

1. Розпакуйте папку `Lab7_Vlad` до `C:\Users\stsdu\source\repos`.
2. Visual Studio -> **File -> Open -> Folder** -> виберіть `Lab7_Vlad`.
3. Дочекайтеся завершення конфігурації CMake з vcpkg. Якщо конфігурація не завершилася: **Project -> Delete Cache and Reconfigure**.
4. **Build -> Build All**. Повинно бути `Build All succeeded`.
5. Біля зеленої кнопки запуску виберіть і почергово запустіть через **Ctrl+F5**:
   - `Lab7_Regression_Demo.exe` — бібліотека, сценарії помилок, RAII, поширення винятків;
   - `Lab7_Regression_AntipatternDemo.exe` — антипатерни int/string і object slicing;
   - `Lab7_Regression_Tests.exe` — модульні тести Google Test, усі мають бути PASSED;
   - `Lab7_Regression_NegativeTest.exe` — **навмисно помилкова** збірка бібліотеки, очікується FAILED у Google Test.
6. Запустіть `Lab7_Regression_Tests.exe` повторно: усі коректні тести знову повинні пройти.
7. Зробіть окремі скриншоти: демонстраційної програми, антипатернів, успішних тестів, навмисно невдалого тесту.
8. Завантажте в окремий репозиторій GitHub **вихідний код**, не папку `out`.

## Якщо Visual Studio повідомляє `Could not find GTest`

Переконайтеся, що ввімкнено використання vcpkg та що `vcpkg.json` містить `gtest` і `builtin-baseline`. У пакеті шлях CMakePresets налаштовано для VS 18 Insiders. Якщо інстальована інша редакція VS, змініть лише `CMAKE_TOOLCHAIN_FILE` на фактичний шлях vcpkg.cmake.

## Пояснення негативного тесту

Для негативного запуску збирається окремий варіант бібліотеки з `LAB7_INJECT_BUG`. Він навмисно порушує сильну гарантію: частково оновлює внутрішній стан перед винятком. Вивід `FAILED` є **передбаченим результатом експерименту**, а не дефектом основної програми. Цей тест не входить у типовий набір CTest.

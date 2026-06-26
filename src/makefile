.PHONY: all install uninstall run test gcov_report cppcheck valgrind clang format clean dist dvi

LIBRARY = s21_tetris.a
C_FLG = -std=c11 -Wall -Wextra -Werror
CHECK_FLG = -lcheck -lm -lsubunit
MODE = 0
GCOV = 0
OBJECTS_FLS = $(patsubst %.c,%.o, $(notdir $(SOURCES)))
OBJECTS_DIR = $(addprefix ./objects/, $(OBJECTS_FLS))

ifeq ($(MODE), 0)
	SOURCES = $(wildcard ./brick_game/tetris/*.c ./brick_game/tetris/figure/*.c)
else ifeq ($(MODE), 1)
	SOURCES = $(filter-out ./gui/cli/main.c, $(wildcard ./brick_game/tetris/*.c ./brick_game/tetris/figure/*.c ./gui/cli/*.c))
else
	SOURCES = $(filter-out ./tests/run_tests.c, $(wildcard ./brick_game/tetris/*.c ./brick_game/tetris/figure/*.c ./tests/*.c))
endif

ifeq ($(GCOV), 0)
	GCOV_FLG =
else
	GCOV_FLG = -fprofile-arcs -ftest-coverage -lgcov
endif

all: $(LIBRARY)

$(LIBRARY): clean
	@mkdir -p ./objects
	@gcc -c $(C_FLG) $(GCOV_FLG) $(SOURCES)
	@mv $(OBJECTS_FLS) ./objects
	@ar rcs $(LIBRARY) $(OBJECTS_DIR)

install:
	@$(MAKE) --no-print-directory MODE=1 $(LIBRARY)
	@gcc -o ./gui/cli/main.out $(C_FLG) ./gui/cli/main.c $(LIBRARY) -lncurses

uninstall:
	@rm -f ./gui/cli/main.out
	@rm -f ./high_score.txt
	@rm -f ./README.html

run:
ifneq ($(wildcard ./gui/cli/main.out),)
	@./gui/cli/main.out
endif
	@true

test:
	@$(MAKE) --no-print-directory MODE=2 $(LIBRARY)
	@gcc -o ./tests/run_tests.out $(C_FLG) $(GCOV_FLG) ./tests/run_tests.c $(LIBRARY) $(CHECK_FLG)
	@clear
	@./tests/run_tests.out

gcov_report:
	@$(MAKE) --no-print-directory GCOV=1 test
	@mkdir -p gcov_report
	@lcov --capture --directory . --output-file ./gcov_report/lcov.info > /dev/null
	@genhtml ./gcov_report/lcov.info --output-directory ./gcov_report > /dev/null
	@sleep 1
	@find -type f \( -name "*.gcda" -o -name "*.gcno" \) -exec rm -rf {} \;
	@xdg-open gcov_report/index.html > /dev/null 2>&1

cppcheck:
	@clear
	@cppcheck --enable=all --check-level=exhaustive --error-exitcode=1 --inconclusive --suppress=missingIncludeSystem --suppress=constParameterPointer --std=c11 --language=c ./brick_game/tetris ./gui/cli ./tests 2>&1 | grep -v "information"

valgrind:
ifneq ($(wildcard ./tests/run_tests.out),)
	@valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes ./tests/run_tests.out 2>&1 | grep "ERROR"
endif
	@true

clang:
	@find -type f \( -name "*.c" -o -name "*.h" \) -exec clang-format -n --style=Google {} + 2>&1 | grep -Eo "^\.[^:]+" | sort -u

format:
	@find -type f \( -name "*.c" -o -name "*.h" \) -exec clang-format -i --style=Google {} +

clean:
	@rm -rf $(LIBRARY) ./gcov_report ./objects ./README.html ./s21_tetris.tar.gz ./gui/cli/main.out ./tests/run_tests.out

dist: clean
	@mkdir -p distribution
	@cp -r ./brick_game ./distribution
	@cp -r ./gui ./distribution
	@cp -r ./includes ./distribution
	@cp -r ./tests ./distribution
	@cp -r ./diagram.png ./distribution
	@cp -r ./makefile ./distribution
	@tar -czf s21_tetris.tar.gz ./distribution
	@rm -r ./distribution

dvi:
	@echo '<!DOCTYPE html>' > ./README.html
	@echo '<html lang="ru">' >> ./README.html
	@echo '<head>' >> ./README.html
	@echo '    <meta charset="UTF-8">' >> ./README.html
	@echo '    <meta name="viewport" content="width=device-width, initial-scale=1.0">' >> ./README.html
	@echo '    <title>README.html</title>' >> ./README.html
	@echo '    <style>' >> ./README.html
	@echo '        body { font-family: Arial, sans-serif; margin: 40px; background-color: #f5f5f5; }' >> ./README.html
	@echo '        .container { max-width: 1200px; margin: 0 auto; background: white; padding: 30px; border-radius: 10px; box-shadow: 0 0 20px rgba(0,0,0,0.1); }' >> ./README.html
	@echo '        h1 { color: #2c3e50; text-align: center; border-bottom: 3px solid #3498db; padding-bottom: 20px; }' >> ./README.html
	@echo '        h2 { color: #34495e; border-left: 4px solid #3498db; padding-left: 15px; margin-top: 30px; }' >> ./README.html
	@echo '        h3 { color: #7f8c8d; margin-top: 25px; }' >> ./README.html
	@echo '        .figure-types { display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 20px; margin: 20px 0; }' >> ./README.html
	@echo '        .figure { background: #ecf0f1; padding: 15px; border-radius: 8px; text-align: center; }' >> ./README.html
	@echo '        .controls { background: #e8f6f3; padding: 20px; border-radius: 8px; margin: 20px 0; }' >> ./README.html
	@echo '        .scoring { background: #fef9e7; padding: 20px; border-radius: 8px; margin: 20px 0; }' >> ./README.html
	@echo '        .technical { background: #f4f4f4; padding: 20px; border-radius: 8px; margin: 20px 0; }' >> ./README.html
	@echo '        table { width: 100%; border-collapse: collapse; margin: 15px 0; }' >> ./README.html
	@echo '        th, td { border: 1px solid #bdc3c7; padding: 12px; text-align: left; }' >> ./README.html
	@echo '        th { background-color: #3498db; color: white; }' >> ./README.html
	@echo '        .key { background: #2c3e50; color: white; padding: 5px 10px; border-radius: 4px; font-family: monospace; }' >> ./README.html
	@echo '        ul { line-height: 1.6; }' >> ./README.html
	@echo '        .architecture { background: #e8f4fd; padding: 20px; border-radius: 8px; margin: 20px 0; }' >> ./README.html
	@echo '    </style>' >> ./README.html
	@echo '</head>' >> ./README.html
	@echo '<body>' >> ./README.html
	@echo '    <div class="container">' >> ./README.html
	@echo '        <h1>Документация к игре «Тетрис»</h1>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Описание игры</h2>' >> ./README.html
	@echo '        <p>Классическая аркадная игра «Тетрис», реализованная на языке программирования «C» с использованием библиотеки ncurses для терминального интерфейса. Игра включает в себя все основные механики: падающие фигуры, вращение, очистку линий и систему подсчёта очков.</p>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Основные возможности</h2>' >> ./README.html
	@echo '        <ul>' >> ./README.html
	@echo '            <li>Семь классических типов фигур</li>' >> ./README.html
	@echo '            <li>Вращение фигур</li>' >> ./README.html
	@echo '            <li>Горизонтальное перемещение фигур</li>' >> ./README.html
	@echo '            <li>Ускоренное падение фигур</li>' >> ./README.html
	@echo '            <li>Превью следующей фигуры</li>' >> ./README.html
	@echo '            <li>Автоматическая очистка заполненных линий</li>' >> ./README.html
	@echo '            <li>Система подсчёта очков и уровней</li>' >> ./README.html
	@echo '            <li>Сохранение максимального рекорда</li>' >> ./README.html
	@echo '            <li>Десять уровней сложности с увеличивающейся скоростью</li>' >> ./README.html
	@echo '        </ul>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Типы фигур</h2>' >> ./README.html
	@echo '        <div class="figure-types">' >> ./README.html
	@echo '            <div class="figure"><strong>I</strong><br>прямая фигура (линия)</div>' >> ./README.html
	@echo '            <div class="figure"><strong>O</strong><br>квадратная фигура</div>' >> ./README.html
	@echo '            <div class="figure"><strong>T</strong><br>T-образная фигура</div>' >> ./README.html
	@echo '            <div class="figure"><strong>S</strong><br>S-образная фигура</div>' >> ./README.html
	@echo '            <div class="figure"><strong>Z</strong><br>Z-образная фигура</div>' >> ./README.html
	@echo '            <div class="figure"><strong>J</strong><br>J-образная фигура</div>' >> ./README.html
	@echo '            <div class="figure"><strong>L</strong><br>L-образная фигура</div>' >> ./README.html
	@echo '        </div>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Управление</h2>' >> ./README.html
	@echo '        <div class="controls">' >> ./README.html
	@echo '            <table>' >> ./README.html
	@echo '                <tr><th>Действие</th><th>Клавиши</th><th>Описание</th></tr>' >> ./README.html
	@echo '                <tr><td>Начать игру</td><td><span class="key">ENTER</span></td><td>Запускает новую игру или перезапускает после окончания</td></tr>' >> ./README.html
	@echo '                <tr><td>Пауза</td><td><span class="key">P</span></td><td>Приостанавливает/возобновляет игру</td></tr>' >> ./README.html
	@echo '                <tr><td>Выход</td><td><span class="key">ESC</span></td><td>Завершает игру</td></tr>' >> ./README.html
	@echo '                <tr><td>Влево</td><td><span class="key">←</span> или <span class="key">A</span></td><td>Перемещает фигуру влево</td></tr>' >> ./README.html
	@echo '                <tr><td>Вправо</td><td><span class="key">→</span> или <span class="key">D</span></td><td>Перемещает фигуру вправо</td></tr>' >> ./README.html
	@echo '                <tr><td>Вниз</td><td><span class="key">↓</span> или <span class="key">S</span></td><td>Ускоряет падение фигуры</td></tr>' >> ./README.html
	@echo '                <tr><td>Вращение</td><td><span class="key">SPACE</span> или <span class="key">R</span></td><td>Поворачивает фигуру по часовой стрелке</td></tr>' >> ./README.html
	@echo '            </table>' >> ./README.html
	@echo '        </div>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Система очков и уровней</h2>' >> ./README.html
	@echo '        <div class="scoring">' >> ./README.html
	@echo '            <h3>Очки за очистку линий:</h3>' >> ./README.html
	@echo '            <ul>' >> ./README.html
	@echo '                <li><strong>1 линия:</strong> 100 очков</li>' >> ./README.html
	@echo '                <li><strong>2 линии:</strong> 300 очков</li>' >> ./README.html
	@echo '                <li><strong>3 линии:</strong> 700 очков</li>' >> ./README.html
	@echo '                <li><strong>4 линии:</strong> 1500 очков</li>' >> ./README.html
	@echo '            </ul>' >> ./README.html
	@echo '            <h3>Дополнительные очки:</h3>' >> ./README.html
	@echo '            <ul>' >> ./README.html
	@echo '                <li><strong>Ускоренное падение:</strong> +1 очко за каждый ряд</li>' >> ./README.html
	@echo '            </ul>' >> ./README.html
	@echo '            <h3>Система уровней:</h3>' >> ./README.html
	@echo '            <ul>' >> ./README.html
	@echo '                <li>Каждые 600 очков повышают уровень на 1</li>' >> ./README.html
	@echo '                <li>Максимальный уровень: 10</li>' >> ./README.html
	@echo '                <li>Каждый уровень увеличивает скорость падения фигур</li>' >> ./README.html
	@echo '            </ul>' >> ./README.html
	@echo '        </div>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Техническая архитектура</h2>' >> ./README.html
	@echo '        <div class="architecture">' >> ./README.html
	@echo '            <h3>Структура проекта:</h3>' >> ./README.html
	@echo '            <ul>' >> ./README.html
	@echo '                <li><strong>brick_game/tetris</strong> - логика игры</li>' >> ./README.html
	@echo '                <li><strong>gui/cli</strong> - терминальный интерфейс</li>' >> ./README.html
	@echo '                <li><strong>includes</strong> - заголовочные файлы</li>' >> ./README.html
	@echo '                <li><strong>tests</strong> - модульные тесты</li>' >> ./README.html
	@echo '            </ul>' >> ./README.html
	@echo '            <h3>Основные компоненты:</h3>' >> ./README.html
	@echo '            <ul>' >> ./README.html
	@echo '                <li><strong>Конечный автомат:</strong> управляет состояниями игры</li>' >> ./README.html
	@echo '                <li><strong>Игровое поле:</strong> матрица 10×20 для основной игры</li>' >> ./README.html
	@echo '                <li><strong>Система фигур:</strong> семь типов с поддержкой вращения</li>' >> ./README.html
	@echo '                <li><strong>Обнаружение коллизий:</strong> проверка столкновений фигур</li>' >> ./README.html
	@echo '                <li><strong>Обработка линий:</strong> удаление заполненных рядов</li>' >> ./README.html
	@echo '            </ul>' >> ./README.html
	@echo '        </div>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Технические характеристики</h2>' >> ./README.html
	@echo '        <div class="technical">' >> ./README.html
	@echo '            <ul>' >> ./README.html
	@echo '                <li><strong>Язык программирования:</strong> «C» (стандарт C11)</li>' >> ./README.html
	@echo '                <li><strong>Компилятор:</strong> GCC</li>' >> ./README.html
	@echo '                <li><strong>Библиотека интерфейса:</strong> ncurses</li>' >> ./README.html
	@echo '                <li><strong>Размер игрового поля:</strong> 10×20 блоков</li>' >> ./README.html
	@echo '                <li><strong>Размер превью:</strong> 4×4 блока</li>' >> ./README.html
	@echo '                <li><strong>Покрытие тестами:</strong> больше 80%</li>' >> ./README.html
	@echo '                <li><strong>Архитектурный принцип:</strong> структурное программирование</li>' >> ./README.html
	@echo '            </ul>' >> ./README.html
	@echo '        </div>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Компиляция и запуск</h2>' >> ./README.html
	@echo '        <div class="technical">' >> ./README.html
	@echo '            <h3>Основные команды Makefile:</h3>' >> ./README.html
	@echo '            <ul>' >> ./README.html
	@echo '                <li><span class="key">make all</span> - компилирует библиотеку игры</li>' >> ./README.html
	@echo '                <li><span class="key">make install</span> - устанавливает игру</li>' >> ./README.html
	@echo '                <li><span class="key">make run</span> - запускает игру</li>' >> ./README.html
	@echo '                <li><span class="key">make test</span> - запускает модульные тесты</li>' >> ./README.html
	@echo '                <li><span class="key">make gcov_report</span> - генерирует отчёт покрытия тестами</li>' >> ./README.html
	@echo '                <li><span class="key">make clean</span> - очищает файлы</li>' >> ./README.html
	@echo '                <li><span class="key">make uninstall</span> - удаляет игру</li>' >> ./README.html
	@echo '            </ul>' >> ./README.html
	@echo '        </div>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <h2>Условия победы и поражения</h2>' >> ./README.html
	@echo '        <p><strong>Цель игры</strong> - набрать как можно больше очков, очищая горизонтальные линии и повышая уровень сложности</p>' >> ./README.html
	@echo '        <p><strong>Игра завершится</strong> в том случае, если фигура достигнет верхней границы игрового поля</p>' >> ./README.html
	@echo '' >> ./README.html
	@echo '        <footer style="text-align: center; margin-top: 50px; padding-top: 20px; border-top: 2px solid #ecf0f1; color: #7f8c8d;">' >> ./README.html
	@echo '            <p>Автор разработки реализации игры «Тетрис» maryroev (ToTo)</p>' >> ./README.html
	@echo '            <p><em>© Все права защищены (All Rights Reserved)</em></p>' >> ./README.html
	@echo '        </footer>' >> ./README.html
	@echo '    </div>' >> ./README.html
	@echo '</body>' >> ./README.html
	@echo '</html>' >> ./README.html
	@sleep 1
	@xdg-open ./README.html > /dev/null 2>&1
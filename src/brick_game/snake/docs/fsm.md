# Каркас конечного автомата Snake

```mermaid
stateDiagram-v2
    [*] --> Ready
    Ready --> Running: Start
    Running --> Paused: Pause
    Paused --> Running: Pause / resume
    Running --> Running: Tick / обычный ход
    Running --> Running: яблоко / рост, очки, уровень
    Running --> Won: длина == 200
    Running --> Lost: стена или собственное тело
    Ready --> Terminated: Terminate
    Running --> Terminated: Terminate
    Paused --> Terminated: Terminate
    Won --> Ready: Start / новая игра
    Lost --> Ready: Start / новая игра
    Won --> Terminated: Terminate
    Lost --> Terminated: Terminate
```

Это схема для старта. При реализации проверьте, что каждое событие из `UserAction`
обрабатывается только в допустимых состояниях.


```
std::deque (от double-ended queue) — это контейнер стандартной библиотеки C++ (заголовок <deque>), который реализует двустороннюю очередь. Он позволяет быстро добавлять и удалять элементы с обоих концов — и в начале, и в конце — за амортизированное константное время O(1)
```

```
inline — разрешает определять эту переменную в заголовочном файле (.h / .hpp) и подключать его в несколько .cpp-файлов без ошибки линковки о множественном определении (multiple definition). Во всей программе будет существовать ровно один экземпляр этой константы.
```
```
constexpr — говорит компилятору, что значение известно ещё на этапе компиляции (и переменную нельзя менять). Это позволяет использовать kMaxSnakeLength там, где требуются константные выражения — например, как размер обычного массива (int body[kMaxSnakeLength];) или параметр шаблона (std::array<Point, kMaxSnakeLength>).
```
```

```
```

```
```

```
```

```
```

```
```

```

```

```
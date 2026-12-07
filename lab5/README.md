# Лабораторная работа № 5

CMake, OpenCV и NuGet. Для команд ниже нужен терминал в каталоге `lab5`.

## A. Статическая библиотека C++

CMake собирает библиотеку `complex_numbers` и отдельное приложение `complex_demo`. Приложение связывается с библиотекой через `target_link_libraries`. Оно проверяет четыре операции и отказ при делении на ноль.

```bash
cmake -S cmake -B build/cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build/cmake --config Release
ctest --test-dir build/cmake -C Release --output-on-failure
```

В одноконфигурационной сборке приложение находится в `build/cmake/example`. Для генератора Visual Studio исполняемый файл находится в подкаталоге `Release`.

## B. Обнаружение лиц с OpenCV

Скачайте архив исходников OpenCV 4.x и распакуйте в каталог `opencv-src`. Ниже сборка нужных модулей. Для Visual Studio выберите x64.

```bash
cmake -S opencv-src -B build/opencv -DCMAKE_BUILD_TYPE=Release -DBUILD_LIST=core,imgproc,imgcodecs,objdetect -DBUILD_TESTS=OFF -DBUILD_PERF_TESTS=OFF -DBUILD_EXAMPLES=OFF -DBUILD_opencv_apps=OFF -DWITH_PROTOBUF=OFF
cmake --build build/opencv --config Release
cmake --install build/opencv --config Release --prefix "$PWD/build/opencv-install"
```

Укажите каталог файла `OpenCVConfig.cmake` из установленной копии и соберите проект с включённой целью `face_demo`.

```bash
cmake -S cmake -B build/cmake -DBUILD_FACE_DEMO=ON -DOpenCV_DIR=/path/to/opencv-config
cmake --build build/cmake --config Release
build/cmake/faces/face_demo input.jpg opencv-src/data/haarcascades/haarcascade_frontalface_alt2.xml output.png
```

Первый аргумент указывает исходную фотографию, второй — файл каскада, третий — отдельный файл для результата. Консоль показывает число найденных лиц. Приложение рисует прямоугольники вокруг обнаруженных лиц.

## C. Пакет NuGet

`Seftl.ISRPO.ComplexNumbers` версии `1.0.0` содержит тип `ComplexNumber` и четыре публичных метода. Метод `ToSystemComplex` с модификатором `internal` доступен внутри сборки библиотеки. В проекте `Consumer` зависимость оформлена через `PackageReference`.

```bash
dotnet pack nuget/ComplexNumbers/ComplexNumbers.csproj -c Release -o nuget/packages
dotnet restore nuget/Consumer/Consumer.csproj --source "$PWD/nuget/packages"
dotnet run --no-restore --project nuget/Consumer/Consumer.csproj
```

Публикация на nuget.org выполняется из авторизованного аккаунта с собственным ключом для этого пакета. Команда берёт значение из переменной окружения `NUGET_API_KEY`.

```bash
dotnet nuget push nuget/packages/Seftl.ISRPO.ComplexNumbers.1.0.0.nupkg --source https://api.nuget.org/v3/index.json --api-key "$NUGET_API_KEY"
```

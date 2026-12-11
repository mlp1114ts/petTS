# petTS

A super lightweight desktop pet that comes with some mini games.

# Build
## Windows and MinGW

* First, download the SDL3 from https://github.com/libsdl-org/SDL, It's recommended to use version 3.4.2, this is the development configuration.

* Run the script `makeAssets.py` to generate `C/assets.h`.

* if you get an `ImportError`, please run:
> pip install numpy opencv-python zopflipng

* Copy the `C Headers` to `./include` and copy the `libSDL3.dll.a` to `./lib`.

* Next, just run:
> ./build.bat -t

* Then will generate `pet.exe`.

* Copy `SDL3.dll` to the same directory as `pet.exe` and you can run `pet.exe`!

* If you statically compiled SDL3, then you can run:
> ./build.bat

## Linux

* Build SDL3 from source:
> cmake -S . -B build

> make

> make install

* (If it says dependencies are missing, just follow its instructions. These dependencies aren't large.)

* Run `python3 makeAssets.py`

* Run `gcc -O3 -s C/main.c -o pet -lSDL3` and finish.

## Others

This project is cross-platform, but it may not perform as well on other platforms compared to Windows.

# Usage

Launch the program and see a cute pony!
![waiting](images/waiting.png)

Press `B`, it will start a catch-the-ball mini-game.
![balling](images/balling.png)

Press `U`, it will start a popping-bubbles mini-game.
![bubbleing](images/bubbling.jpg)

# License

* This Project licensed under the MIT license, please see LICENSE for details.

* SDL3 licensed under a Zlib license: https://github.com/libsdl-org/SDL/blob/main/LICENSE.txt

* In future versions, this project will use resources from the Station Pudding: https://mlp.puudding.top

* The My Little Pony franchise is the property of Hasbro Inc.
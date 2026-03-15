@echo off
cd ImageSteganography-master
if not exist "steg_app.exe" (
    echo [demo] Compiling C++ application...
    g++ -o steg_app main.cpp src/*.cpp -O2 -Dcimg_display=0 -Dcimg_use_png -lpthread -lpng -lz
)
echo [demo] Launching GUI...
python gui.py
pause
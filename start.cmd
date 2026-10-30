@echo off
cd /d "%~dp0"
echo Rhythia offsets: http://127.0.0.1:4188
python -m http.server 4188 --bind 127.0.0.1 --directory public

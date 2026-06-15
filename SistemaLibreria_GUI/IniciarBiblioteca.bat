@echo off
title Sistema de Biblioteca UCSM
echo Iniciando servidor de la biblioteca...

:: Iniciar el servidor C++ en una nueva ventana minimizada
start /min SistemaLibreria.exe

:: Esperar 2 segundos para asegurar que el servidor levantó
timeout /t 2 /nobreak > NUL

:: Abrir el navegador por defecto en la ruta local
echo Abriendo navegador...
start http://localhost:8080

echo Todo listo! Puedes cerrar esta ventana negra.
exit

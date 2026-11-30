#!/bin/sh
set -eu
salida=$(mktemp)
trap 'rm -f "$salida"' EXIT
for metodo in 1 2 3; do
    printf '1\n4\n%s\n32\n32\n' "$metodo" | ./simulador --rapido > "$salida"
    grep -q '\[30s\].*eliminado' "$salida"
    grep -q '\[30s\] Acceso' "$salida"
    grep -q 'No se pudo guardar' "$salida"
    grep -q 'Promedio de accesos:' "$salida"
    grep -q 'Estadisticas finales' "$salida"
    echo "Integracion metodo $metodo: OK"
done
if printf '0\n4\n1\n32\n32\n' | ./simulador --rapido > "$salida"; then
    echo 'Error: acepto parametros invalidos'; exit 1
fi

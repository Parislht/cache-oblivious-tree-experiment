Comparativa de Estructuras de Datos: Cache-Oblivious Tree vs Linked BST
Integrantes
- Paris Lenard Herrera Torres - Código: 202310100

El objetivo es demostrar cómo una estructura diseñada para ser "amigable con la caché" supera en velocidad de consulta a una estructura tradicional de punteros cuando se manejan grandes volúmenes de datos.

Parámetros del ExperimentoBasado en la configuración definida en el código:
- Número de elementos (N): 1,000,000
- Número de consultas (Q): 1,000,000
- Número de experimentos (T): 5
- Tipo de dato: Enteros de 32 bits
- Block size target (B): 64 bytes

Resultados Obtenidos

Según las mediciones realizadas en el sistema:

Promedio Build (ms):
- Caché-ObliviusTree: 1530.400	

- Linked BST (Punteros): 260.600


Promedio Search (ms):
- Caché-ObliviusTree: 204.000

- Linked BST (Punteros): 546.600


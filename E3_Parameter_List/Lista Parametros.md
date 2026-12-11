# Entregable #3: Lista de Parámetros a medir para cada componente

## Parámetros LM555
**Frecuencia de Oscilación**

Para el estudiantado que usará los circuitos de medición, será útil determinar la exactitud de la frecuencia de oscialción de la señal de salida que presenta cada temporizador, respecto al arreglo de resistores y capacitores del circuito de medición. Esto les permitirá ahorrar tiempo en la bísqueda de fuentes de error en sus prácticas de laboratorio y proyectos. 

Para medir la frecuencia, se ajustarán trimmers de forma que se obtengan valores de resistencia exactos para obtener una frecuencia estable, estos datos se introducen en el firmware, donde se compara el valor medido de la frecuencia de la señal de salida con el valor teórico. Al ajustar el valor de los trimmers, se aisla de cierta forma la fuente de error de este parámetro únicamente al funcionamiento interno. 


**Supply Voltage** (Revisión)

Conocer la tensión de alimentación, permite obtener una vista sobre la potencia que consume el circuito integrado, y el estado del pin VCC, además de determinar si esta tensión está dentro del rango admisible de acuerdo con el datahseet. 

**TheresHold Voltage**

De acuerdo con el datasheet, el *TheresHold Voltage* es el 0.667 de la tensión de alimentación. Para la configuración astable, este valor es vital para que se de una correcta oscilación y estable. Además, conocer este valor revela información sobre la comparación entre el divisor de tensión interno del timer con el externo. 
## Parámetros LM741 y LF353.
**Bias Current (Corriente de polarización)**

La medición de las corrientes de bias es importante, debido a que variaciones significativas en este parámetro respecto a sus magnitudes normales, son fuente de otros fallos dentro de los ampliifcadores operacionales, como por ejemplo el *DC Offset Voltage*. Al tratarse de corrientes que entran al amplificador operacional, su valor puede revelar información sobre el estado de la impedancia de entrada del amplificador operacional, donde su estado es importante para aplicaciones de acoples de impedancia en circuitos multietapa. 


**DC Offset Voltage**

El *DC Offset Voltage* se puede ver como una representación o indicador del buen o mal estado de la circuitería interna, ya que es un  parámetro producto de variaciones entre los transistores internos y altas corrientes de bias. Conocer el rango de  magnitudes de  esta variable permite determinar qué tan fiel es la saturación de las señales hacia los rieles de alimentación. Esto es importante en aplicaciones donde se requieran realizar operaciones matemáticas con los OPAMPS.

**Slewrate**

El slewrate es una métrica importante para determinar si un amplificador operacional es apto o no para aplicaciones de alta frecuencia. Donde variaciones adversas pueden resultar en degradación o distorsiones de señales, efectos adversos para aplicaciones como amplificadores de instrumentación, o umbrales muy cortos de activación para otros componentes. 

**CMRR**

La razón de rechazo de modo común (CMRR) es un parámetro importante, porque indica la capacidad de un amplificador operacional para eliminar el ruido y las interferencias eléctricas que entran por igual en sus dos terminales. En aplicaciones como los amplificadores diferenciales, es vital rechazar el ruido, de forma que este no se amplifique. 







# Entregable 2: Resumen de la investigación del proceso ATP y ATE


## Introducción

En la industria de los circuitos integrados y semiconductores, es vital conocer en su proceso de manufactura las etapas de *Assembly, Testing y Packaging* (ATP). Donde el proceso de *Testing* es vital para determinar la calidad y el estado del circuito integrado, y de esta forma, los fabricantes pueden garantizar rangos de operación y demás características disponibles en sus respectivas hojas de datos.

Sin embargo, debido a la necesidad de probar un gran número de circuitos integrados en poco tiempo y a su miniaturización, este proceso de prueba exige un sistema rápido, confiable y seguro que satisfaga el ritmo de producción en el proceso ATP. Es por ello que en la industria se emplean los *Automated Test Equipment* (ATE). Estos son los sistemas responsables de medir los parámetros eléctricos de diversos circuitos integrados, así como de evaluar la respuesta de estos ante estímulos. 

En este sentido, el Proyecto Eléctrico se inspira en el proceso ATP, con el objetivo principal de diseñar y construir un sistema de medición para, además de verificar el correcto funcionamiento de los circuitos integrados empleados en los cursos de Laboratorio de Electrónica, caracterizar cada unidad mediante la medición de parámetros eléctricos.


## **Etapa 1 — cómo prueba la industria**
1. **¿Qué es un ATE ("Automated Test Equipment")?**


De acuerdo con [1] sistemas ATE de señal mixta son sistemas sofisticados controlados por computadora que realizan pruebas automáticas de dispositivos bajo prueba (DUT), los cuales abarcan desde componentes individuales, circuitos integrados (IC) tanto encapsulados como sin encapsular y placas de circuito hasta sistemas completos. El control del ATE se lleva a cabo mediante software. El ATE genera y aplica estímulos al circuito integrado, detecta y digitaliza las respuestas de este y analiza dichas respuestas. Los sistemas ATE actuales se componen de los siguientes cinco módulos funcionales: *Estímulo, Medición, Control del Probador, Procesamiento y Manejo de señales*.


 **¿Qué es una prueba paramétrica?**

Según [2] pruebas paramétricas miden propiedades eléctricas fundamentales como la resistencia, la capacitancia y las características de corriente-tensión en obleas de semiconductores antes de que estas se corten y encapsulen. Estas pruebas ayudan a los ingenieros a detectar defectos de manera temprana, ajustar con precisión los procesos de fabricación y garantizar que los dispositivos cumplan con los estándares de rendimiento.

Además, existe una herramienta llamada PMU (Parametric Measurement Unit), estas son tarjetas que miden diferentes aspectos del circuito integrado y se encuentran dentro del ATE. Según la fuente consultada, este fabricante maneja 3 tipos de PMU: *Voltage or Current Measurement Card*, *Device Power Supply Card* y *Pin Electronics Card*. [3]

 **¿Por qué no se prueba un circuito integrado con un multímetro común?**

Según [1] la elevada demanda en el mercado de la electrónica de consumo, la dificultad y el alto coste de fabricación de los equipos internos de prueba, provocó el surgimiento de fabricantes externos de sistemas de pruebas automatizadas (ATE). Además, la tendencia a miniaturizar los circuitos integrados y su venta por lote, exige un sistema rápido, confiable y seguro que satisfaga el ritmo de producción en el proceso ATP, ante esto, es imposible emplear medidores multifuncionales de sobremesa. 

2. **En el datasheet de cada CI, ¿cuál tabla contiene los límites (mínimo/típico/máximo) de cada parámetro eléctrico? ¿Por qué el fabricante define un rango en vez de un solo valor exacto?**

Generalmente las tablas que muestran estos rangos de valores se llaman *Electrical Characteristics*

**Según los datasheets consultados, en todos los casos 
3. ¿En qué etapas de fabricación se prueba un CI — antes o después de encapsularlo? ¿Cambia lo que se puede medir en cada una?**

De acuerdo con `ATP-II-Clase1a.pdf`, la etapa de prueba se realiza luego de encapsularlo, en una etapa llamada burn-in. Además, por las fuentes consultadas se emplean sockets donde se prueban los integrados, por lo que necesariamente tuvo que pasar por las etapas de "chip attach", "epoxy" y "ball attach", las cuales hacen referencia al encapsulado y la conexión del chip con el substrato y este con el resto del mundo. Sin embargo, hay otras pruebas que se realizan después del encapsulado.

## **Etapa 2 — comparar su método con el industrial**

4. **¿Qué tan preciso es el ADC de un Arduino Nano frente al equipo que investigaron en la etapa 1? ¿Qué implica eso para qué tan confiables pueden ser sus mediciones?**

La cantidad de bits en el ADC del microcontrolador a seleccionar es crucial pues tiene un impacto directo en la fidelidad de las mediciones a implementar, porque entre más bits, captura de mejor manera la dinámica de las señales de prueba y se obtienen márgenes de error más exactos según lo esperado. 

Al consultar [4], al principio de los años ochenta, la tecnología permitía hasta 10 o 12 bits de resolución en el proceso de conversión de señales de analógicas a digital. 
Actualmente se cuenta con ADCs especializados de hasta 18 bits, esto presenta un inconveniente para la reproducibilidad e implementación del proyecto por lo que el Arduino Nano, no posee los suficientes bits de presición 


5. **La industria prueba miles de unidades por lote; ustedes van a medir una o pocas. ¿Cambia eso el propósito real de la prueba que están diseñando?**

El propósito real de las pruebas a realizar en los circuitos integrados, es verificar mediante la medición de parámetros de cada circuito integrado el estado del mismo de una forma rápida y fácil de interpretar para el estudiantado en el laboratorio. Esto no cambia el propósito, puesto que al implementar el diseño en PCB, los futuros estudiantes serán capaces de utilizar el sistema varias veces a lo largo de los cursos, por lo que con las capacidades del microcontrolador propuesto (STM32) se puede lograr una reproducibilidad de las pruebas a una escala apropiada para lo que exige el laboratorio.

## **Etapa 3 — conectar cada parámetro con una causa de falla**


6. **Para cada parámetro que están considerando medir: si ese valor se saliera del rango del datasheet, ¿qué tuvo que pasar *dentro* del componente para que eso ocurra?**

Si un parámetro se sale del rango indicado por el fabricante, significa que alguna etapa interna del circuito dejó de comportarse como fue diseñada. TI explica que mediante la caracterización eléctrica se puede localizar e identificar la causa física de una falla dentro del dado [11]. Por ejemplo, en los LM741 y LF353 un cambio en el *input offset voltage* o en las corrientes de entrada puede relacionarse con un desbalance en la etapa diferencial de entrada [6][7]. En el LM555, cambios en *trigger voltage* o *threshold voltage* pueden relacionarse con los comparadores o con la red interna que fija sus referencias [5].

Respecto a los amplificadores operacionales:

1.La tensión de Offset es simplemente la diferencia entre las corrientes de polarización de entrada de cada lado , multiplicada por los valores de sus respectivas resistencias de realimentación, según [15], esta tensión se debe principalmente a 3 factores: la corriente de bias, la corriente de offset de entrada y la tensión de offset de entrada. Esta tensión puede incrementar su valor de manera significativa, debido a cambios inesperados en los valores de corrientes de Bias, esto suele suceder en aplicaciones de altas impedancias. [12]


2.Según [14] la ganancia de lazo cerrado en CC está determinada por la ganancia en lazo abierto en CC  del amplificador operacional. Por tanto, la estabilidad de la ganancia de lazo abierto en CC determina la estabilidad de la ganancia de lazo cerrado en CC. La estabilidad de la ganancia de lazo abierto en CC depende de diversos factores, tales como la relación de rechazo de la fuente de alimentación (PSRR), la temperatura y las variaciones del proceso de fabricación. Por ejemplo el aumento en temperatura puede provocar que varíe la tensión de encendido de los transistores internos, y esta variación es distinta para todos porque no son exactamente iguales. En [14], se muestra cómo disminuye la ganancia de lazo abierto en un amplificador operacional de presición, conforme aumenta la temperatura.

3.Las corrientes de polarización de entrada pueden afectar a la salida del amplificador. Si, por ejemplo, hay una resistencia de valor elevado en serie con la entrada del amplificador operacional, la corriente de polarización de entrada (IIB) circula a través de ella y añade un desfase (offset).[17]

Las etapas de entrada en algunos amplificadores operacionales con compensación de corriente de polarización poseen muchas de las ventajas de la etapa de entrada bipolar simple, a saber: bajo ruido de tensión, bajo desplazamiento (*offset*) y baja deriva. Además, presentan una corriente de polarización baja y bastante estable frente a la temperatura. Sin embargo, su ruido de corriente no es óptimo y el emparejamiento de sus corrientes de polarización es deficiente.Estos dos últimos efectos secundarios indeseables se deben a que la corriente de polarización externa resulta de la diferencia entre la fuente de corriente de compensación y la corriente de base del transistor de entrada; ambas corrientes presentan ruido inevitablemente.
 [16]

4.Particularmente para el LM555, en su datasheet [5], se muestra cómo se desplaza la gráfica de la corriente vs la tensión de alimentación a diferentes puntos de operación de temperatura. Estos cambios significativos en las gráficas, muestran la importancia de las condiciones de temperatura y en la operación del circuito integrado.


7. **Busquen si existen modos de falla documentados para amplificadores operacionales y temporizadores (términos útiles: "op-amp aging", "op-amp failure mechanisms", "IC reliability wearout"). ¿Alguno de esos modos se refleja en los parámetros que ya tienen en su lista? (ver `ATP-II Clase 1b.pdf`, diapositivas "Environmental Enemies" e "Ions & Alpha Particles" — describen un mecanismo a nivel de empaquetado que desplaza el voltaje de umbral de un transistor; pregúntense qué le pasaría a un amplificador diferencial si eso le ocurriera de forma distinta a cada transistor del par de entrada)**


En el caso de los amplificadores operacionales, de acuerdo con [18] se describen 3 niveles en los que se pueden presentar mecanismos de fallos; nivel de dispositivo, nivel de empaquetado y nivel de sistema, se muestran las causas para cada nivel:

**Nivel de dispositivo**: se debe principalmente a la temperatura, factor relacionado con el envejecimiento del material y las variaciones en el comportamiento de los portadores de carga.La deriva de la tensión umbral del transistor (threshold voltage drift) se origina por un comportamiento anómalo de los portadores y por el envejecimiento del óxido provocado por las fluctuaciones de temperatura. La tensión umbral aumenta debido a la congelación de portadores a bajas temperaturas y disminuye a causa de la inyección de portadores calientes a altas temperaturas.Por otra parte, la deriva del valor de resistencia se debe a cambios en la resistividad y a deformaciones por estrés térmico inducidas por la temperatura. Además, existe una atenuación de la capacitancia, la cual debe al envejecimiento de los materiales dieléctricos. Las altas temperaturas aceleran la degradación por oxidación del dieléctrico, donde la constante dieléctrica disminuye.

 **Nivel de empaquetado**: acumulación del estrés térmico provocada por las fluctuaciones de temperatura. Condicionada por las características del material y el proceso de fabricación, la delaminación del encapsulado se origina debido a la diferencia en los coeficientes de expansión térmica de los distintos materiales. El estrés térmico constante degrada la fuerza de adhesión en el encapsulado. Las altas temperaturas y los defectos en el proceso de encapsulado aceleran este fenómeno, perjudicando el sellado y la disipación de calor. 
 Por otra parte, la rotura de las conexiones por hilo (*wire bonding*) se debe a daños por fatiga térmica y a alteraciones en las propiedades del material. Las bajas temperaturas vuelven frágil el hilo, mientras que las altas temperaturas lo ablandan; los ciclos prolongados de estrés térmico generan y propagan grietas, y las desviaciones en el proceso aumentan el riesgo de rotura, las uniones de soldadura también están sujetas a estos fenómenos.


**Nivel de sistema**: El fallo a nivel de sistema es el resultado final de la acumulación e interacción de fallos a nivel de dispositivo y de encapsulado. La secuencia típica de activación es la siguiente:
 1. Inicio a nivel de dispositivo: las fluctuaciones de temperatura provocan una deriva de la tensión umbral  y una atenuación de la capacitancia. Estos fenómenos degradan la precisión de la polarización interna y de la ruta de señal, generando una reducción significativa de rendimiento. 
 2. Agravamiento a nivel de encapsulado: el estrés térmico provoca la delaminación del encapsulado, la rotura de los hilos de conexión (*wire bonds*) y el agrietamiento de las uniones de soldadura. Esto aumenta la resistencia térmica, degrada la disipación de calor e introduce ruido por contacto eléctrico intermitente.
 3. Amplificación por acoplamiento: un encapsulado degradado  eleva la temperatura  de la unión, lo que acelera aún más el envejecimiento a nivel de dispositivo. A la inversa, un dispositivo con deriva (*drift*) puede consumir un exceso de corriente, calentando el encapsulado y acelerando la fluencia (*creep*) de las uniones de soldadura. 

 Además, existen modos de envejecimiento documentados. Texas Instruments describe mecanismos de desgaste como electromigración, TDDB, NBTI y efectos de portadores calientes; además, señala que NBTI y HCI pueden producir desplazamientos de parámetros durante la vida útil del circuito [8]. Si uno de estos mecanismos afectara de forma distinta a los transistores del par diferencial de un amplificador operacional, se perdería parte del apareamiento entre ellos y podría aumentar el *Input Offset Voltage*. Por esto, parámetros como offset, ganancia o corrientes de entrada pueden servir como indicadores externos de una posible degradación interna.


![Diagrama de fallos]("C:\Users\HP\OneDrive\Pictures\Capturas de pantalla\Diagrama de fallos.png")




8. **Los componentes electrónicos no fallan siempre de la misma forma a lo largo de su vida útil. Investiguen si hay distintas etapas de falla (por ejemplo, al inicio de su vida útil vs. tras mucho uso) y qué distingue a cada una. (ver `ATP-II-Clase1a.pdf`, diapositiva "Burn-In" — la curva de tasa de falla contra tiempo)**

La vida útil de un componente suele representarse mediante la *bathtub curve*, formada por tres etapas [9]. Primero aparece la etapa de fallas tempranas o *infant mortality*, asociada principalmente con defectos de fabricación; para detectar este tipo de problemas se emplean pruebas aceleradas como el *burn-in* [10]. Luego se encuentra la vida útil normal, donde la tasa de fallas es relativamente baja y aproximadamente constante. Finalmente aparece la etapa de *wear-out*, en la que la tasa de falla aumenta por mecanismos de degradación acumulada. Por esto, una falla al inicio de la vida del componente no necesariamente tiene la misma causa que una falla después de mucho tiempo de operación.

9. **Para el LM555 en particular: revisen su diagrama de bloques interno (en su datasheet, no en el material del curso). ¿Qué bloque determina los umbrales de disparo/tiempo? Si ese bloque se desajustara con el uso o la temperatura, ¿cuál parámetro externo cambiaría primero — y es ese parámetro algo que ya están midiendo?**

Según el diagrama de bloques del LM555 [5], los umbrales son determinados por una red divisora resistiva interna y dos comparadores. Esta red genera referencias cercanas a \(1/3V_{CC}\) y \(2/3V_{CC}\), utilizadas por las entradas *trigger* y *threshold*. Si este bloque se desajustara por temperatura o degradación, los primeros parámetros externos en cambiar serían precisamente el *trigger voltage* y el *threshold voltage*. Además, una variación de estos niveles modificaría el tiempo o frecuencia generado por el temporizador, porque el capacitor alcanzaría los puntos de conmutación antes o después de lo esperado. Estos parámetros aparecen en las características eléctricas del fabricante y pueden medirse en la prueba propuesta [5].


[1]: [https://ieeexplore.ieee.org/abstract/document/618036?casa\_token=Bgh9gn59owAAAAAA\:KGQhCgGxGX0Qxn1ckjCH4nunGQpJtvvE8yZTeTByt5QHe58pgxoZb67E7Eoznw\_LLeocmvbF9SA](https://ieeexplore.ieee.org/abstract/document/618036?casa_token=Bgh9gn59owAAAAAA\:KGQhCgGxGX0Qxn1ckjCH4nunGQpJtvvE8yZTeTByt5QHe58pgxoZb67E7Eoznw_LLeocmvbF9SA)

[2]: [https://www.formfactor.com/blog/2025/parametric-test-ensuring-accuracy-in-semiconductor-development/](https://www.formfactor.com/blog/2025/parametric-test-ensuring-accuracy-in-semiconductor-development/)

[3]: [https://www.ti.com/lit/ab/sbaa678/sbaa678.pdf?ts=1787712428912&ref\_url=https%253A%252F%252Fclaude.ai%252F](https://www.ti.com/lit/ab/sbaa678/sbaa678.pdf?ts=1787712428912\&ref_url=https%253A%252F%252Fclaude.ai%252F)

[4]: [https://ieeexplore.ieee.org/abstract/document/7805852?casa\_token=Wg2frv\_9W9IAAAAA\:lC0s2LRJFnSI8PDMiuoRnt8HAuLqL3A-Kte3J1qDp86pEXJ0LfNKLarhrkF3ZJPpqCnd7RC-6Z4](https://ieeexplore.ieee.org/abstract/document/7805852?casa_token=Wg2frv_9W9IAAAAA\:lC0s2LRJFnSI8PDMiuoRnt8HAuLqL3A-Kte3J1qDp86pEXJ0LfNKLarhrkF3ZJPpqCnd7RC-6Z4)

[5]: [https://www.ti.com/lit/ds/symlink/lm555.pdf?ts=1787755965066&ref\_url=https%253A%252F%252Fwww.google.com%252F](https://www.ti.com/lit/ds/symlink/lm555.pdf?ts=1787755965066\&ref_url=https%253A%252F%252Fwww.google.com%252F)

[6]: [https://www.ti.com/lit/ds/symlink/lf353.pdf?ts=1787753002948&ref\_url=https%253A%252F%252Fwww.google.com%252F](https://www.ti.com/lit/ds/symlink/lf353.pdf?ts=1787753002948\&ref_url=https%253A%252F%252Fwww.google.com%252F)

[7]: [https://www.ti.com/lit/ds/symlink/lm741.pdf?ts=1787741493738&ref\_url=https%253A%252F%252Fwww.google.com%252F](https://www.ti.com/lit/ds/symlink/lm741.pdf?ts=1787741493738\&ref_url=https%253A%252F%252Fwww.google.com%252F)

[8]: [https://www.ti.com/lit/an/sprabx4b/sprabx4b.pdf](https://www.ti.com/lit/an/sprabx4b/sprabx4b.pdf)

[9]: [https://www.ti.com/quality-reliability/reliability/terminology.html](https://www.ti.com/quality-reliability/reliability/terminology.html)

[10]: [https://www.ti.com/quality-reliability/reliability/testing.html](https://www.ti.com/quality-reliability/reliability/testing.html)

[11]: [https://www.ti.com/quality-reliability/faqs/failure-analysis.html](https://www.ti.com/quality-reliability/faqs/failure-analysis.html)

[12]: https://www.analog.com/en/resources/analog-dialogue/articles/simple-op-amp-measurements.html

[13]: https://www.ti.com/lit/an/slyt367/slyt367.pdf

[14]: https://www.ti.com/lit/an/slyt374/slyt374.pdf?ts=1788117600475

[15]: https://www.ti.com/lit/ta/ssztaj8/ssztaj8.pdf?ts=1788143783696&ref_url=https%253A%252F%252Fwww.google.com%252F
[16]: https://www.analog.com/media/en/training-seminars/tutorials/MT-038.pdf

[17]: https://www.edn.com/input-bias-current-matters-in-precision-measurements/

[18]: https://pdf.sciencedirectassets.com/271470/1-s2.0-S0026271426X20078/1-s2.0-S0026271426002234/main.pdf?X-Amz-Security-Token=IQoJb3JpZ2luX2VjEGEaCXVzLWVhc3QtMSJHMEUCIAFT991vNITLOxKITwc0MMwqBwLNO4JO9eWEeboyapK4AiEAgunAKTqHNvZfPrUpLuKLHBDMvjXHP1A71tKTBLtke44qsgUIKhAFGgwwNTkwMDM1NDY4NjUiDELhqjJaUM%2FuNBRhiCqPBWhSeHie2ge83v6x%2BKYVR8Curhs872eebEHgV8UkaTVjFgFstK88zu8DaPbGE8T%2BkiUmt46rdj5UFcxRcA7H1DIWOgzhqVCd2zEpSlw6KFLaP50mVCQT%2B7NRRvg8l5oha8k%2FIo9FQnPig0HSGNlcPaV7LhfII2pBqmeFtA%2FXPkO1hZ3U0Ro782axZ9VYuDhjCGncgVB7ab3c2jqc5wLO3mnqYhM0iXyoHb3hz8zkPzzlzSLEpB9Vl7E9nRwxoZTohTnIxlORIHmwF2wFyXEEaQSZghHxGHtf34hnJ2ixLYRXIOjjwmcI4%2FpXvCyjDrPl%2FpGcKSkfSh%2B%2BMbJ2LC7aTzyELanAd4vUD2Vio6lIDWta%2BvasGFaWjW6MYgB5K2rWPKEK3Po3aE%2Bd2rgSSDegXk01LwYKQDKYBlP92TM1tkn9K9DUZ0n232EE9jPKPzskWkOFnu33C8Aeu1952lmHmPJrSRhu2UoIGPdEJeHUsnOJRAm6z%2FigS%2BLMLnXLdhxscDswlPDU1mlb8q3A%2FNQkay9GpnS%2F7FpIAa6KmHqIDBHMvIlH%2BtqXP91CYzKQT2yEkC5HCquvwOli9mo0lBQ51N9lJSVh4QhFxqvmq5HBVUpK%2FLtUpuxh0K3CqEoH8khC%2BV1sD7FzKJrKzwlIMcboN8QuAlbz9zTL3H4m5kW5GKcUo8e3uOsx7p68X06e2eTM6p%2F%2FXzZYDnzVTt6%2By9%2FBLh5C7U4xD0ldAZfYG7uJNjB7JZx09LdTfXk4oUQ8n0o3FgbIfykOUH6j9jHnWVNocoGf2zqeQ0L7U5oO1y8TIVTT6KwPK3zro5zoQCoTLHrsdt9EQh2IQKMO4aGQVH6AUNDnbabwP8zepVyt8FRyTxIw1ab21AY6sQFEO7Xk8QHqYdLM803p48psMk65QRlfIDybcB%2BZ4Zrmy4rVv2ieaxDpfvY6DePwKMM1UbXyQxiTQaZVYQ1R3agosXd7KdL6tKa2pUexL%2BrQLqXgmTezkm52HR6GO%2F28XF3%2FFmhaNTZiLE6Oc9ohZ780GfA5%2F6Zkj7IWH59fYktFTnBOPsyXNBPlOzDjds7CziFmXlKLO6AXMPqmvAeh7ZkU1dcjhn33rx27lxQ5HKIaf74%3D&X-Amz-Algorithm=AWS4-HMAC-SHA256&X-Amz-Date=20260906T173158Z&X-Amz-SignedHeaders=host&X-Amz-Expires=300&X-Amz-Credential=ASIAQ3PHCVTYZKW6R4AJ%2F20260906%2Fus-east-1%2Fs3%2Faws4_request&X-Amz-Signature=8fe48d9cf9d86ebedae3429e45f95ee6ed0a8ca583d47250fc3925b8dde97047&hash=e6f7f6edd20779622a29c5538a95307fdcbe22e8f75e5d755cb2e121e88a58a1&host=68042c943591013ac2b2430a89b270f6af2c76d8dfd086a07176afe7c76c2c61&pii=S0026271426002234&tid=spdf-7e003e6b-3b51-4c8c-b003-29023cc2dbd0&sid=5a4e2ed74724314eee9919f-4ad3779bca6agxrqa&type=client&tsoh=d3d3LnNjaWVuY2VkaXJlY3QuY29t&rh=d3d3LnNjaWVuY2VkaXJlY3QuY29t&ua=05100256550451500551&rr=a36f35d70b70b2f0&cc=cr

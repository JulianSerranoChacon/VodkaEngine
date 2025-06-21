# RECUPERACIÓN

## Sobre (x)

### Subproblema 1

### Subproblema 2

## Sobre (y)

## Sobre los log

### Porque usar std::format_string para evitar la creación de strings en debug en vez de const char* en log() y warning()

La razón por la que hemos usado format_string en vez de const char* es simplemente que usando const char* la comprobación se hace en runtime, pudiendo dar lugar a errores. Por otra parte, usando format_string se hace una comprobación durante compilación de que cada uno de los argumentos pasados tienen un lugar donde colocarse. Como tenemos que suponer que el usuario 'es idiota', preferimos que el error salte en compilación, pues es más fácil comprobar los errores durante esta.

### Source location y otras razones para usar c++20

Source_location como tal no es enteramente imprescindible, ya que podemos usar las macros que existen en c++17 y c++14 (`__FILE__`, `__LINE__` y `__func__`). Además, aunque format_string mencionado en el apartado anterior no está en la librería std en c++17, si que hay una librería, `fmt`, que se puede usar en c++17. 

Aún así, preferimos usar c++20 porque [patat]. 
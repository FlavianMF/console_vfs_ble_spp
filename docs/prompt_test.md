Quero que você elabore um componente para fazer o controle interno de saida do console

Quero que esse componente faça o controle das saídas registradas para printf.

Ele deve ter uma função de entrada de funções do estile vprintf, para acumular
isso dentro de um buffer, para que o s_custom_vfs_write possa encaminhar o
conteudo para varias saídas

Então para usar esse componente eu terei um custom_vfs_init() e depois terei as
funções custom_vfs_add_printf() adicionando as minhas saídas

Foque em modularidade, não quero que esse componente tenha dependencias externas
incluidas diretamente no código, tudo precisa ser passado através das funções
de configuração

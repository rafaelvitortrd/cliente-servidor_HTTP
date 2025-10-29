# Cliente e Servidor HTTP em C para Windows
# Aluno: Rafael Vitor Teixeira Rezende Dutra

Este projeto implementa um cliente e servidor HTTP simples em C para Windows:

- Servidor HTTP: serve arquivos de um diretório local para clientes HTTP.  
- Cliente HTTP: acessa URLs, baixa arquivos ou exibe diretórios e salva os arquivos no disco.


## Servidor HTTP

- Aceita conexões TCP na porta configurada (padrão: 8080).  
- Atende requisições HTTP `GET`.  
- Retorna arquivos ou listas de diretório em HTML simples.  
- Suporta múltiplos clientes sequenciais.  
- Gera mensagens de log no terminal: conexão, requisição, arquivo servido.

## Cliente HTTP

- Download de arquivos, salvando em `downloads`.  
- Exibição de conteúdo de diretórios (URLs terminadas em `/`).  
- Tratamento de erros HTTP (ex: código diferente de 200).  

## Para compilar(makefile)
  mingw32-make -f makefile.mak
## executar o servidor
  servidor.exe diretorio(meusite)
## executar client
  cliente.exe url/arquivo
  exemplo: cliente.exe http://localhost:8080/teste.png  


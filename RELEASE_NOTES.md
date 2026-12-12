Primeira versão estável do **SaveHarbor** para PlayStation 5 desbloqueado!

### Como usar

1. Aguarde o backup atual terminar e encerre a versão anterior antes de atualizar.
2. Instale pelo **Payload Manager NG** usando a fonte oficial (`https://raw.githubusercontent.com/PauloHenriqueJr/ps5-saveharbor/main/payloads.json`) ou execute `SaveHarbor_v1.0.0.elf` manualmente.
3. Ao iniciar, o SaveHarbor registra/atualiza automaticamente o atalho **SaveHarbor** (`SVHB00001`) na aba **Mídia** da tela inicial do PS5 e mantém o serviço de backup ativo em segundo plano como `saveharbor.elf`.
4. Abra o painel direto pela aba **Mídia** do PS5 ou pelo navegador do celular/computador em `http://<IP-do-PS5>:9056/`.

### Novidades da v1.0.0

- **Nome real dos jogos + busca e filtros na aba Restaurar:** lê automaticamente os metadados do PS5 (`param.json`) e PS4 (`param.sfo`) para exibir o título real do jogo junto do Title ID, com busca instantânea e filtros **Todos / PS5 / PS4**.
- **Download direto de saves em `.zip` pelo navegador:** baixe qualquer save (último backup, snapshot diário ou versão anterior) direto para o celular ou computador sem precisar tirar o USB nem abrir FTP.
- **Modo discreto de notificações:** opção nas **Configurações** para ocultar avisos de progresso (`%`) e de jogo aberto durante a jogatina, mantendo apenas alertas essenciais.
- **Pausar e Retomar pelo painel + contagem de jogos na fila:** pause o serviço com 1 clique no **Resumo** (ideal antes de desconectar o USB) e veja quantos jogos estão aguardando fechar.
- **Gestão inteligente do atalho em Mídia (`SVHB00001`):** atualiza automaticamente `icon0.png` e `param.json` quando mudam entre versões, além do botão **Reinstalar atalho em Mídia** em Configurações.
- **Aba Log turbinada:** filtro rápido (*Todos* / *Avisos e erros*) + botões **Copiar log** e **Baixar log (.txt)**.
- **8 idiomas completos sincronizados (painel + notificações do PS5):** Português (Brasil), English, Español, Français, Deutsch, Italiano, 日本語 e 简体中文.
- **Processo identificado como `saveharbor.elf`** e catálogo oficial do **Payload Manager NG** (`payloads.json` + `payload_icons.json`).

### Observações

- Mantém 100% de compatibilidade com os backups, snapshots diários, `PS5SavesBackup.id` e `backup.conf` de versões anteriores.
- O envio para o Google Drive permanece opcional (habilitado em compilações com credenciais OAuth próprias).
- Use o painel somente em rede local confiável, pois ele não exige senha.

# AGENTS.md — regras para agentes de IA neste repositório

## 1. Versionamento (obrigatório a cada mudança)

O plugin segue [Semantic Versioning](https://semver.org) simplificado,
no formato `MAJOR.MINOR.PATCH` (ex.: `1.1.0`).

Fonte única da verdade:

- `src/qs-core.h` → `#define QS_VERSION "x.y.z"`
- `install/common/desktop.sh` → `Version=x.y.z` (manter sincronizado)

**Toda vez que a IA alterar o código, a versão DEVE subir no mesmo
commit**, pela regra:

| Tipo de mudança | Exemplos | O que sobe |
|---|---|---|
| Funcionalidade nova, recurso novo, teste novo | nova seção, novo teste, label de versão | `MINOR`: `1.x.0` (zera o patch) |
| Correção, docs, refactor sem comportamento novo | bugfix, `SECURITY.md`, `AGENTS.md`, lint, seam de teste | `PATCH`: `1.0.x` |
| Quebra de compatibilidade | mudança de API/contrato | `MAJOR`: só com aval explícito do dono |

A versão aparece discreta na interface: tag `vX.Y.Z` no canto inferior
direito da página principal (classe CSS `qs-version`).

Checklist do commit:

1. Mudou `src/`, `tests/`, `install/` ou docs? Suba `QS_VERSION`.
2. Sincronize `install/common/desktop.sh`.
3. Teste `test-plugin.c` (`/plugin/version_format` e
   `/plugin/build_structure`) valida formato e exibição.

## 2. Padrões de código

- Sem tabs, sem comentários `//`, `/* */` ou `#` no código (exceto shebang `#!/bin/sh` e diretivas `#include/#define`), sem `g_print`, sem `TODO`.
- Proibido comentar código: comentário piora o código; código deve ser autoexplicativo e legível com bons nomes de variáveis, funções e tipos.
- Se decisão de produto realmente não couber no código, registrar em `docs/produto.md` com mensagem ultra clara e direta, resumo de 1-3 linhas, só decisão de produto, nunca comentário de código.
- Agents proibidos de criar comentários; remover comentário existente ao tocar no arquivo.
- `git diff --check` limpo; `sh tests/test-lint.sh` verde.
- Nunca executar ferramentas reais de sistema nos testes: usar
  `tests/fakebin` (PATH prefixado) e `QS_FAKE_LOG` como prova.
- Sem display, testes de UI dão skip (`gtk_init_check`).

## 3. Commits

- 1 commit por tarefa, na branch de trabalho; sem push sem aval.
- Mensagens no formato `tipo(área): descrição curta`.

## 4. Encerramento do trabalho (build da release)

Quando o dono disser que o trabalho está concluído/encerrado:

1. Rodar `sh build/build.sh` (ou `make build`): compila `src/` e grava
   `release/x86_64-linux/libquicksettings.so` (artefato local, não
   rastreado no git).
2. Rodar `sh scripts/smoke.sh` para validar o `.so`.
3. Subir a versão em `src/qs-core.h` + `install/common/desktop.sh`
   (regra da seção 1) no mesmo commit, sem commitar binário.
4. Só publicar no GitHub (`sh release/publish.sh`, precisa de `gh`
   autenticado ou `GITHUB_TOKEN`) com aval explícito do dono.

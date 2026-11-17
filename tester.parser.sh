#!/usr/bin/env bash
# =============================================================================
#  tester_parser.sh - testeur du parser de push_swap (sujet v1.2)
#
#  Usage    : ./tester_parser.sh [-q] [-v] [-p]
#               -q, --quiet     n'affiche que les echecs
#               -v, --valgrind  verifie aussi fuites et erreurs memoire
#               -p, --perf      verifie aussi les seuils 100 et 500 nombres
#  Variables: PS=./push_swap  CK=./checker_linux
#
#  Categories de tests :
#    E : l'entree est invalide      -> "Error\n" sur stderr, rien sur stdout
#    S : l'entree est valide        -> pas d'Error, checker_linux repond OK
#    N : aucun argument             -> aucune sortie
#    C : le sujet ne tranche pas    -> on affiche votre comportement
#    = : deux ecritures equivalentes -> meme sortie
#  Code retour : 0 si tout est gere, 1 sinon.
# =============================================================================

PS="${PS:-./push_swap}"
CK="${CK:-./checker_linux}"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

QUIET=0
USE_VG=0
PERF=0
for opt in "$@"; do
	case "$opt" in
		-q|--quiet) QUIET=1 ;;
		-v|--valgrind) USE_VG=1 ;;
		-p|--perf) PERF=1 ;;
		-h|--help) sed -n '2,17p' "$0"; exit 0 ;;
		*) echo "Option inconnue : $opt"; exit 2 ;;
	esac
done

if [ -t 1 ]; then
	RED=$'\e[31m'; GRN=$'\e[32m'; YEL=$'\e[33m'; BLD=$'\e[1m'; RST=$'\e[0m'
else
	RED=""; GRN=""; YEL=""; BLD=""; RST=""
fi

[ -x "$PS" ] || { echo "push_swap introuvable ($PS). Lancez make, ou PS=/chemin ./tester_parser.sh"; exit 2; }
[ -x "$CK" ] || { echo "checker introuvable ($CK). chmod +x checker_linux, ou CK=/chemin ./tester_parser.sh"; exit 2; }
command -v timeout >/dev/null || { echo "La commande timeout est requise (coreutils)."; exit 2; }
command -v shuf >/dev/null || { echo "La commande shuf est requise (coreutils)."; exit 2; }
if [ "$USE_VG" = 1 ] && ! command -v valgrind >/dev/null; then
	echo "${YEL}valgrind introuvable : option -v ignoree.${RST}"
	USE_VG=0
fi

PASS=0
FAIL=0
SECTION=""
DESC=""
FAILS=()
CHOICES=()
RC=0
CK_RES=""
VG_MSG=""
CMD=""

# ----------------------------------------------------------------------------
#  Outils
# ----------------------------------------------------------------------------
sec() {
	SECTION="$1"
	printf '\n%s== %s ==%s\n' "$BLD" "$1" "$RST"
}

run_ps() {
	timeout 10 "$PS" "$@" >"$TMP/out" 2>"$TMP/err"
	RC=$?
}

crashed() {
	[ "$RC" -ge 124 ]
}

cmdstr() {
	CMD="$(printf '%q ' "${PS##*/}" "$@")"
}

has_arg() {
	local x="$1" a
	shift
	for a in "$@"; do
		[ "$a" = "$x" ] && return 0
	done
	return 1
}

err_is_error() {
	printf 'Error\n' | cmp -s - "$TMP/err"
}

# Execute les operations (stdout de push_swap) avec checker_linux.
# Les options sont retirees et chaque argument est decoupe en nombres.
verify_sorted() {
	local ck=() a w
	set -f
	for a in "$@"; do
		case "$a" in
			--simple|--medium|--complex|--adaptive|--bench) continue ;;
		esac
		for w in $a; do
			ck+=("$w")
		done
	done
	set +f
	CK_RES="$("$CK" "${ck[@]}" <"$TMP/out" 2>&1)"
	[ "$CK_RES" = "OK" ]
}

vg_ok() {
	[ "$USE_VG" = 1 ] || return 0
	valgrind -q --leak-check=full --show-leak-kinds=all \
		--errors-for-leak-kinds=all --error-exitcode=42 \
		"$PS" "$@" >/dev/null 2>"$TMP/vg"
	if [ $? -eq 42 ]; then
		VG_MSG="$(grep -m1 -E 'Invalid|lost|uninitialised|Conditional' "$TMP/vg" \
			| sed 's/^==[0-9]*== //')"
		[ -z "$VG_MSG" ] && VG_MSG="voir la sortie de valgrind"
		return 1
	fi
	return 0
}

# report <raison vide si ok> [args de push_swap]
report() {
	local why="$1" show
	shift
	cmdstr "$@"
	show="${DESC:-$CMD}"
	DESC=""
	[ "${#show}" -gt 110 ] && show="${show:0:110}..."
	if [ -z "$why" ] && [ "$#" -gt 0 ] && ! vg_ok "$@"; then
		why="fuite memoire ou erreur valgrind : $VG_MSG"
	fi
	if [ -z "$why" ]; then
		PASS=$((PASS + 1))
		[ "$QUIET" = 1 ] || printf '  %s✓%s %s\n' "$GRN" "$RST" "$show"
	else
		FAIL=$((FAIL + 1))
		printf '  %s✗%s %s\n      %s→ %s%s\n' "$RED" "$RST" "$show" "$RED" "$why" "$RST"
		FAILS+=("[$SECTION] $show  →  $why")
	fi
}

# ----------------------------------------------------------------------------
#  E : entree invalide, doit donner Error sur stderr et rien sur stdout
# ----------------------------------------------------------------------------
E() {
	local why=""
	run_ps "$@"
	if crashed; then
		why="CRASH ou TIMEOUT (code retour $RC)"
	else
		if ! err_is_error; then
			if [ -s "$TMP/err" ]; then
				why="stderr incorrect : \"$(head -c 40 "$TMP/err" | tr '\n' ' ')\" au lieu de \"Error\""
			else
				why="entree invalide acceptee : aucune erreur detectee"
			fi
		fi
		if [ -s "$TMP/out" ]; then
			why="${why:+$why ; }des operations sont affichees sur stdout"
		fi
	fi
	report "$why" "$@"
}

# ----------------------------------------------------------------------------
#  S : entree valide, pas d'Error, le checker doit repondre OK
# ----------------------------------------------------------------------------
S() {
	local why=""
	run_ps "$@"
	if crashed; then
		why="CRASH ou TIMEOUT (code retour $RC)"
	elif err_is_error; then
		why="\"Error\" affiche alors que l'entree est valide"
	elif has_arg --bench "$@"; then
		if [ ! -s "$TMP/err" ]; then
			why="--bench : rien affiche sur stderr"
		elif grep -qv '^\[bench\]' "$TMP/err"; then
			why="--bench : stderr contient autre chose que des lignes [bench]"
		fi
	elif [ -s "$TMP/err" ]; then
		why="stderr non vide : \"$(head -c 40 "$TMP/err" | tr '\n' ' ')\""
	fi
	if [ -z "$why" ] && ! verify_sorted "$@"; then
		why="checker_linux repond \"${CK_RES:0:30}\" au lieu de OK"
	fi
	report "$why" "$@"
}

# ----------------------------------------------------------------------------
#  N : aucune sortie attendue
# ----------------------------------------------------------------------------
N() {
	local why=""
	run_ps "$@"
	if crashed; then
		why="CRASH ou TIMEOUT (code retour $RC)"
	elif [ -s "$TMP/out" ] || [ -s "$TMP/err" ]; then
		why="sortie inattendue (stdout ou stderr non vide)"
	fi
	report "$why" "$@"
}

# ----------------------------------------------------------------------------
#  C : le sujet ne tranche pas. Echec seulement en cas de crash ou de
#      sortie incoherente. Sinon on note votre choix.
# ----------------------------------------------------------------------------
C() {
	local res="" show
	run_ps "$@"
	cmdstr "$@"
	show="$CMD"
	[ "${#show}" -gt 90 ] && show="${show:0:90}..."
	if crashed; then
		report "CRASH ou TIMEOUT (code retour $RC)" "$@"
		return
	fi
	if err_is_error && [ ! -s "$TMP/out" ]; then
		res="refuse (Error)"
	elif verify_sorted "$@"; then
		res="accepte et trie (OK)"
	elif [ -z "$CK_RES" ] && [ ! -s "$TMP/out" ]; then
		res="accepte, aucun nombre, rien affiche"
	else
		report "accepte mais le checker repond \"${CK_RES:0:30}\"" "$@"
		return
	fi
	printf '  %s~%s %s  →  %s\n' "$YEL" "$RST" "$show" "$res"
	CHOICES+=("$show  →  $res")
}

# ----------------------------------------------------------------------------
#  = : deux ecritures equivalentes doivent donner la meme sortie
#      usage : SAME -- args A -- args B
# ----------------------------------------------------------------------------
SAME() {
	local A=() B=() to=A why="" da db
	shift
	while [ $# -gt 0 ]; do
		if [ "$1" = "--" ]; then
			to=B
		elif [ "$to" = A ]; then
			A+=("$1")
		else
			B+=("$1")
		fi
		shift
	done
	run_ps "${A[@]}"
	cp "$TMP/out" "$TMP/outA"
	local rcA=$RC
	run_ps "${B[@]}"
	if [ "$rcA" -ge 124 ] || crashed; then
		why="CRASH ou TIMEOUT"
	elif ! cmp -s "$TMP/outA" "$TMP/out"; then
		why="les deux ecritures ne donnent pas la meme sortie"
	fi
	cmdstr "${A[@]}"; da="${CMD#* }"
	cmdstr "${B[@]}"; db="${CMD#* }"
	DESC="meme sortie :  $da  ≡  $db"
	report "$why" "${A[@]}"
}

rand_list() {
	shuf -i 0-99999 -n "$1" | awk '{print $1 - 50000}'
}

# perf <n> <seuil pass> <seuil good> <seuil excellent>
perf() {
	local n=$1 pass=$2 good=$3 exc=$4 worst=0 i ops why="" level="insuffisant" arr
	for i in 1 2 3 4 5; do
		mapfile -t arr < <(rand_list "$n")
		run_ps "${arr[@]}"
		if crashed; then why="CRASH ou TIMEOUT"; break; fi
		if ! verify_sorted "${arr[@]}"; then why="checker repond \"${CK_RES:0:30}\""; break; fi
		ops=$(wc -l <"$TMP/out")
		[ "$ops" -gt "$worst" ] && worst=$ops
	done
	if [ -z "$why" ]; then
		if [ "$worst" -lt "$exc" ]; then level="excellent"
		elif [ "$worst" -lt "$good" ]; then level="bon"
		elif [ "$worst" -lt "$pass" ]; then level="minimum"
		else why="$worst operations dans le pire cas : seuil minimum ($pass) depasse"
		fi
	fi
	DESC="$n nombres aleatoires x5 : pire cas $worst operations ($level)"
	report "$why"
}

# ============================================================================
#  1. Arguments vides
# ============================================================================
sec "1. Arguments vides ou faits d'espaces"
E ""
E " "
E "   "
E $'\t'
E 1 "" 2
E "" 1
E 1 ""
E "1 2" ""
E --bench ""

# ============================================================================
#  2. Validite des nombres
# ============================================================================
sec "2. Caracteres invalides"
E abc
E x
E 1a
E a1
E 1 2 x
E "1 2 x"
E 1 2 3x
E 1.5
E 1,5
E 0x1F
E 1e3
E é1
E "１２"
E $'1\x01'

sec "3. Signes mal places"
E +
E -
E ++5
E --5
E +-5
E -+5
E 5-
E 5+
E 4-5
E "- 5"
E "+ 5"
E "5 -"
E "1 - 2"
E 1 - 2

sec "4. Depassements de int"
E 2147483648
E -2147483649
E 2147483647 2147483648
E "1 2147483648"
E 4294967296
E 4294967297
E -4294967296
E 1 4294967297
E 9223372036854775808
E 18446744073709551617
E 99999999999999999999
E -99999999999999999999
E 99999999999999999999999999999999999999
E 00000000000000000000002147483648

sec "5. Doublons"
E 1 1
E 1 2 1
E 1 2 3 4 5 3
E 1 +1
E 01 1
E 007 7
E 0 -0
E 0 00
E -0 0
E -1 -1
E 2147483647 2147483647
E -2147483648 -2147483648
E "1 2" 3 "2"
E "4 5" 4
E "1 2 1"
E "1 1"

sec "6. Options invalides ou erreurs avec options"
E --foo 1 2
E --Simple 1 2
E --SIMPLE 1 2
E -simple 1 2
E -- 1 2
E --simpl 1 2
E --simple1 1 2
E "--simple 1 2"
E --bench --foo 1 2
E --simple 3 2 3
E --adaptive 0 one 2 3
E --bench 1 a
E --complex 1 1
E --simple ""

# ============================================================================
#  7. Entrees valides
# ============================================================================
sec "7. Valeurs valides"
S 42
S 0
S -1
S -0
S 00
S 007
S -0012
S 0000000000000000000001
S 007 8 -0012
S 2147483647
S -2147483648
S -2147483648 2147483647
S 2147483647 -2147483648
S 1 2
S 2 1
S 1 2 3
S 3 2 1
S 2 1 3
S 1 3 2
S 2 3 1
S 3 1 2
S 2 1 3 6 5 8
S 5 4 3 2 1
S 1 2 3 4 5
S 4 67 3 87 23
S -1 0 1
S 1 0 -1
S -5 3 -2 8 -9 0

sec "8. Plusieurs nombres dans un argument"
S "42"
S " 42 "
S "42 "
S "4 5 9 7"
S "4 5 9 7 "
S " 4 5 9 7"
S "  4   5   9  7  "
S "3 2 1"
S "-5 3 -2 8"
S "3 2" 1 "5 4"
S "3 2" 1 "5 4 "
S 3 "2 1"
S "5" "4 3" "2" "1"
SAME -- "4 5 9 7" -- 4 5 9 7
SAME -- "4 5 9 7 " -- 4 5 9 7
SAME -- "  4   5   9  7  " -- 4 5 9 7
SAME -- "3 2" 1 "5 4" -- 3 2 1 5 4
SAME -- 3 "2 1" -- 3 2 1

sec "9. Options (pour chaque strategie)"
for f in --simple --medium --complex --adaptive; do
	S $f 42
	S $f 1 2
	S $f 2 1
	S $f 1 2 3
	S $f 3 2 1
	S $f 5 4 3 2 1
	S $f 2 1 3 6 5 8
	S $f "4 5 9 7"
	S $f -5 3 -2 8
	S $f -2147483648 2147483647 0
done
S --bench 42
S --bench 1 2
S --bench 5 4 3 2 1
S --bench --adaptive 4 67 3 87 23
S --adaptive --bench 4 67 3 87 23
S --complex --bench 5 4 3 2 1
S --bench "3 2" 1 "5 4"
S --complex -5 3 1
SAME -- --bench 4 5 9 7 -- 4 5 9 7
SAME -- --adaptive 4 5 9 7 -- 4 5 9 7

sec "10. Aucun argument"
N

sec "11. Aleatoire (verifie par checker_linux)"
for n in 1 2 3 4 5 6 7 10 50 100 500; do
	for i in 1 2; do
		mapfile -t ARR < <(rand_list "$n")
		S "${ARR[@]}"
	done
done
mapfile -t ARR < <(rand_list 30)
for f in --simple --medium --complex --adaptive; do
	S $f "${ARR[@]}"
done

if [ "$PERF" = 1 ]; then
	sec "12. Performance (sujet VI.6)"
	perf 100 2000 1500 700
	perf 500 12000 8000 5500
fi

# ============================================================================
#  13. Comportements que le sujet ne tranche pas
# ============================================================================
sec "13. A decider en equipe (a documenter dans le README)"
C +5
C +5 3
C "+5 3 1"
C +0
C --bench
C --simple
C --simple --complex 3 1 2
C --simple --simple 3 1
C --bench --bench 3 1 2
C --bench --bench --bench 3 1 2
C 3 --simple 1 2
C 3 1 2 --bench
C $'4\t5\t9'
C $'4\n5\n9'

# ============================================================================
#  Resume
# ============================================================================
printf '\n%s================ RESUME ================%s\n' "$BLD" "$RST"
printf 'Tests : %d   %s✓ %d%s   %s✗ %d%s   %s~ %d a decider%s\n' \
	"$((PASS + FAIL))" "$GRN" "$PASS" "$RST" "$RED" "$FAIL" "$RST" \
	"$YEL" "${#CHOICES[@]}" "$RST"

if [ "${#FAILS[@]}" -gt 0 ]; then
	printf '\n%sERREURS NON GEREES :%s\n' "$RED$BLD" "$RST"
	for line in "${FAILS[@]}"; do
		printf '  - %s\n' "$line"
	done
	ALL="$(printf '%s\n' "${FAILS[@]}")"
	printf '\n%sPistes :%s\n' "$BLD" "$RST"
	grep -q 'entree invalide acceptee' <<<"$ALL" \
		&& echo "  - Validation trop permissive : des entrees invalides passent."
	grep -q 'Error" affiche alors' <<<"$ALL" \
		&& echo "  - Validation trop stricte : une entree valide est refusee."
	grep -q 'CRASH' <<<"$ALL" \
		&& echo "  - Crash : segfault, lecture hors limite ou division par zero (disorder avec 0 ou 1 element)."
	grep -q 'des operations sont affichees' <<<"$ALL" \
		&& echo "  - Des operations sortent avant la fin de la validation : tout valider d'abord."
	grep -q 'checker_linux repond' <<<"$ALL" \
		&& echo "  - Mauvais ordre ou mauvais parsing : le tri ne donne pas une pile triee."
	grep -q 'meme sortie' <<<"$ALL" \
		&& echo "  - Une chaine \"4 5 9 7\" doit etre traitee comme 4 5 9 7."
	grep -q 'fuite' <<<"$ALL" \
		&& echo "  - Fuite memoire : liberer sur tous les chemins d'erreur."
	grep -q 'seuil' <<<"$ALL" \
		&& echo "  - Performance : seuil minimum du sujet non atteint."
fi

if [ "${#CHOICES[@]}" -gt 0 ]; then
	printf '\n%sCOMPORTEMENTS A DECIDER (puis documenter) :%s\n' "$YEL$BLD" "$RST"
	for line in "${CHOICES[@]}"; do
		printf '  - %s\n' "$line"
	done
fi

[ "$FAIL" -eq 0 ] && { printf '\n%sTout est gere.%s\n' "$GRN" "$RST"; exit 0; }
exit 1
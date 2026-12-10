
#!/bin/bash

F="data/donations.txt"
mkdir -p data
touch "$F"
chmod 644 "$F"

next_id() {
    echo $(( $(wc -l < "$F") + 1 ))
}

show() {
    awk -F'|' '{printf "%-3s %-10s %-10s %-8s %-4s %-12s %-11s %s\n",$1,$2,$3,$4,$5,$6,$7,$8}' "$1"
}

while true; do
    echo -e "\n1.Add 2.Display 3.Search 4.Update Status 5.Completed 6.Exit"
    read -r -p "Choice: " ch

    case "$ch" in
    1)
        read -r -p "Donor: " d
        read -r -p "Food: " f
        read -r -p "Category: " c
        read -r -p "Quantity: " q
        read -r -p "Pickup location: " l
        read -r -p "Expiry (DD-MM-YYYY): " e

        if [[ -z "$d" || -z "$f" || -z "$c" || -z "$l" ]]; then
            echo "Invalid/empty field"
        elif [[ ! "$q" =~ ^[0-9]+$ ]] || (( q <= 0 )); then
            echo "Quantity must be positive"
        elif [[ ! "$e" =~ ^[0-9]{2}-[0-9]{2}-[0-9]{4}$ ]]; then
            echo "Invalid date format"
        else
            id=$(next_id)
            echo "$id|$d|$f|$c|$q|$l|$e|Available" >> "$F"
            echo "Saved! ID=$id"
        fi
        ;;

    2)
        [[ -s "$F" ]] && show "$F" || echo "No records"
        ;;

    3)
        read -r -p "Food name: " s
        awk -F'|' -v s="$s" 'tolower($3) ~ tolower(s) {print; found=1}
            END {if (!found) print "Not found"}' "$F"
        ;;

    4)
        read -r -p "Donation ID: " i
        read -r -p "New status (Available/Picked/Completed): " st

        if [[ ! "$i" =~ ^[0-9]+$ ]] ||
           [[ ! "$st" =~ ^(Available|Picked|Completed)$ ]]; then
            echo "Invalid ID or status"
        elif ! awk -F'|' -v i="$i" '$1==i{f=1} END{exit !f}' "$F"; then
            echo "ID not found"
        else
            awk -F'|' -v OFS='|' -v i="$i" -v s="$st" \
                '$1==i{$8=s} {print}' "$F" > "$F.tmp" && mv "$F.tmp" "$F"
            echo "Updated!"
        fi
        ;;

    5)
        awk -F'|' '$8=="Completed"{print; f=1}
            END{if (!f) print "No completed donations"}' "$F"
        ;;

    6)
        echo "Exit"
        break
        ;;

    *)
        echo "Invalid choice"
        ;;
    esac
done

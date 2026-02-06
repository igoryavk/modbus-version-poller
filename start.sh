##############################################
#  Right side version checker ################
##############################################

IP="10.97.122.52"


ssh-keygen -R "$IP" 1>/dev/null 2>/dev/null
ssh-keyscan -T 10 -t rsa $IP 2>/dev/null >> ~/.ssh/known_hosts
sshpass -p "owen" scp ./modbus-version-poller "root@$IP:/home/root/"

echo -e "\033[32m\033[1mСкрипт проверки версии прошивки правой платы:\033[0m"
echo "Ждите идет запрос версии..."
sshpass -p "owen" ssh "root@$IP" "/etc/init.d/codesys stop" 1>/dev/null 2>/dev/null
sshpass -p "owen" ssh "root@$IP" "/home/root/modbus-version-poller" 
sshpass -p "owen" ssh "root@$IP" "/etc/init.d/codesys start" 1>/dev/null 2>/dev/null
sshpass -p "owen" ssh "root@$IP" "rm /home/root/modbus-version-poller"

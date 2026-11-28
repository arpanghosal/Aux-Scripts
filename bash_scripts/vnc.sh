
# STEPS TO SET UP VNC IN AN LXPLUS MACHINE
#screen -S vnc
#k5reauth -x -f pagsh
#aklog
#bash
#vncserver -geometry 1800x1000 :2 (session=2 is the port where server is running, might be already occupied, use any free. Play with the resolution as you need)
#k5reauth -x -f pagsh
#aklog
#ctr+a and then d to detach from screen.
#Then (later) change machine number and session number in your file (i think it is impfiles/vnc.sh (config for mac)) –
#In lxplus : cd .vnc; ls and then you can see the pid of the current machine and the channel.


klist -s
if [ $? -ne 0 ];
then
   kinit aghosal
fi


cmd="ssh $@"
echo "Running: $cmd"

tmpf=/tmp/${USER}_ssh_tunnel_lxplus.tmp
ps aux | grep ssh  > $tmpf

# kill process if running
procid=`cat $tmpf | grep "$cmd" | awk '{ print $2 }'` 

rm -f $tmpf


if [[ ! -z $procid ]]; then 
   echo "procid to kill: $procid"
   kill -9 $procid
fi

$cmd -L 5902:localhost:5902 -N -f -l aghosal lxplus774.cern.ch

#vncviewer -passwd ~/.vncpassword
#vncviewer

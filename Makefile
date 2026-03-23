all: exp1_programs exp2_programs exp3_programs exp4_programs

exp1_programs:
	gcc exp1/cmd1.c -o exp1/cmd1
	gcc exp1/cmd2.c -o exp1/cmd2
	gcc exp1/cmd3.c -o exp1/cmd3
	gcc exp1/shell.c -o exp1/shell

exp2_programs:
	gcc exp2/pipe_comm.c -o exp2/pipe_comm -lpthread

exp3_programs:
	gcc exp3/mq_comm.c -o exp3/mq_comm -lpthread

exp4_programs:
	gcc exp4/shm_sender.c -o exp4/shm_sender -lpthread
	gcc exp4/shm_receiver.c -o exp4/shm_receiver -lpthread

clean:
	rm -f exp1/cmd1 exp1/cmd2 exp1/cmd3 exp1/shell
	rm -f exp2/pipe_comm
	rm -f exp3/mq_comm
	rm -f exp4/shm_sender exp4/shm_receiver

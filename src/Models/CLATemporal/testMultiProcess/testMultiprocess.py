from multiprocessing import Process, Queue

def f(q):
    while True:
        cmd = q.get()
        print cmd
        
        if cmd == 'quit':
            return

if __name__ == '__main__':
    q = Queue()
    p = Process(target=f, args=(q,))
    p.start()
    
    q.put('hi')
    #q.put('quit')
    
    
    #p.join()

from collections import deque
class Solution:
    def findOrder(self, numCourses: int, prerequisites: list[list[int]]) -> list[int]:
        if numCourses == 1 or not prerequisites:
            return [i for i in range(0, numCourses)]
        order = []
        courselist = [i for i in range(0, numCourses)]
        courses = set(courselist)
        state = {}
        parent = {}
        def bfs(reqlist,course):
            state = dict.fromkeys(courses, 0)
            state[course] = 1
            q = deque()
            q.append(course)
            courselist.remove(course)
            while(q):
                u = q.popleft()
                for c, p in reqlist:
                    if p == u:
                        parent.setdefault(c, set()).add(u)
                        if state.get(c, 0) == 0:
                            state[c] = 1
                            q.append(c)
                            courselist.remove(c)
                state[u] = 2
        key1 = set()
        key2 = set()
        for i, j in prerequisites:
            key1.add(i)
            key2.add(j)
        if(key2-key1):
            start = (key2-key1).pop()
            bfs(prerequisites, start)
        else:
            return []
        hold = deque()
        for course, pre in parent.items():
            for item in pre:
                if item not in parent and item not in order:
                    order.append(item)
                if course not in order and len(pre) == 1 and item in order:
                    order.append(course)
                elif course not in hold:
                    hold.append(course)
        while(hold):
            held = hold.popleft()
            reqcount = 0
            for item in order:
                if item in parent[held]:
                    reqcount += 1
            if reqcount == len(parent[held]) and held not in order:
                order.append(held)
        while(courselist):
            order.insert(0,courselist.pop())
        if(len(order) < numCourses):
            return []
        return list(order)

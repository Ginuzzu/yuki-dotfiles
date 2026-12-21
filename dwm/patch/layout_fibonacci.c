#if VANITYGAPS_PATCH
void
fibonacci(Monitor *m, int s)
{
	unsigned int i, n;
	int nx, ny, nw, nh;
	int oh, ov, ih, iv;
	int nv, hrest = 0, wrest = 0, r = 1;
	Client *c;

	getgaps(m, &oh, &ov, &ih, &iv, &n);
	if (n == 0)
		return;

	nx = m->wx + ov;
	ny = oh;
	nw = m->ww - 2*ov;
	nh = m->wh - 2*oh;

	for (i = 0, c = nexttiled(m->clients); c; c = nexttiled(c->next)) {
		if (r) {
			if ((i % 2 && (nh - ih) / 2 <= (bh + 2*c->bw))
			   || (!(i % 2) && (nw - iv) / 2 <= (bh + 2*c->bw))) {
				r = 0;
			}
			if (r && i < n - 1) {
				if (i % 2) {
					nv = (nh - ih) / 2;
					hrest = nh - 2*nv - ih;
					nh = nv;
				} else {
					nv = (nw - iv) / 2;
					wrest = nw - 2*nv - iv;
					nw = nv;
				}

				if ((i % 4) == 2 && !s)
					nx += nw + iv;
				else if ((i % 4) == 3 && !s)
					ny += nh + ih;
			}

			if ((i % 4) == 0) {
				if (s) {
					ny += nh + ih;
					nh += hrest;
				}
				else {
					nh -= hrest;
					ny -= nh + ih;
				}
			}
			else if ((i % 4) == 1) {
				nx += nw + iv;
				nw += wrest;
			}
			else if ((i % 4) == 2) {
				ny += nh + ih;
				nh += hrest;
				if (i < n - 1)
					nw += wrest;
			}
			else if ((i % 4) == 3) {
				if (s) {
					nx += nw + iv;
					nw -= wrest;
				} else {
					nw -= wrest;
					nx -= nw + iv;
					nh += hrest;
				}
			}
			if (i == 0)	{
				if (n != 1) {
					nw = (m->ww - iv - 2*ov) - (m->ww - iv - 2*ov) * (1 - m->mfact);
					wrest = 0;
				}
				ny = m->wy + oh;
			}
			else if (i == 1)
				nw = m->ww - nw - iv - 2*ov;
			i++;
		}

		resize(c, nx, ny, nw - (2*c->bw), nh - (2*c->bw), False);
	}
}
#else
void
fibonacci(Monitor *m, int s)
{
	unsigned int i, n;
	int nx, ny, nw, nh;
	int nv, hrest = 0, wrest = 0, r = 1;
	Client *c;

	for (n = 0, c = nexttiled(m->clients); c; c = nexttiled(c->next), n++);
	if (n == 0)
		return;

	nx = m->wx;
	ny = m->wy;
	nw = m->ww;
	nh = m->wh;

	for (i = 0, c = nexttiled(m->clients); c; c = nexttiled(c->next)) {
		if (r) {
			if ((i % 2 && nh / 2 <= (bh + 2*c->bw))
			   || (!(i % 2) && nw / 2 <= (bh + 2*c->bw))) {
				r = 0;
			}
			if (r && i < n - 1) {
				if (i % 2) {
					nv = nh / 2;
					hrest = nh - 2*nv;
					nh = nv;
				} else {
					nv = nw / 2;
					wrest = nw - 2*nv;
					nw = nv;
				}

				if ((i % 4) == 2 && !s)
					nx += nw;
				else if ((i % 4) == 3 && !s)
					ny += nh;
			}

			if ((i % 4) == 0) {
				if (s) {
					ny += nh;
					nh += hrest;
				}
				else {
					nh -= hrest;
					ny -= nh;
				}
			}
			else if ((i % 4) == 1) {
				nx += nw;
				nw += wrest;
			}
			else if ((i % 4) == 2) {
				ny += nh;
				nh += hrest;
				if (i < n - 1)
					nw += wrest;
			}
			else if ((i % 4) == 3) {
				if (s) {
					nx += nw;
					nw -= wrest;
				} else {
					nw -= wrest;
					nx -= nw;
					nh += hrest;
				}
			}
			if (i == 0)	{
				if (n != 1) {
					nw = m->ww - m->ww * (1 - m->mfact);
					wrest = 0;
				}
				ny = m->wy;
			}
			else if (i == 1)
				nw = m->ww - nw;
			i++;
		}

		resize(c, nx, ny, nw - (2*c->bw), nh - (2*c->bw), False);
	}
}
#endif

#if FIBONACCI_DWINDLE_LAYOUT
static void
dwindle(Monitor *m)
{
	dwindle_tree_arrange(m);
}
#endif

#if FIBONACCI_SPIRAL_LAYOUT
static void
spiral(Monitor *m)
{
	fibonacci(m, 0);
}
#endif



#if FIBONACCI_DWINDLE_LAYOUT

static DwindleNode *
dwindle_node_new(Client *c)
{
    DwindleNode *node = calloc(1, sizeof(DwindleNode));
    if (node)
        node->client = c;
    return node;
}

static DwindleNode *
dwindle_tree_find(DwindleNode *node, Client *c)
{
    DwindleNode *found;

    if (!node)
        return NULL;
    if (node->client == c)
        return node;

    found = dwindle_tree_find(node->first, c);
    return found ? found : dwindle_tree_find(node->second, c);
}

static DwindleNode *
dwindle_tree_at(DwindleNode *node, int x, int y)
{
    DwindleNode *found;
    Client *c;

    if (!node)
        return NULL;
    if (node->client) {
        c = node->client;
        return x >= c->x && x < c->x + c->w + 2 * c->bw
            && y >= c->y && y < c->y + c->h + 2 * c->bw
            ? node : NULL;
    }

    found = dwindle_tree_at(node->first, x, y);
    return found ? found : dwindle_tree_at(node->second, x, y);
}

static void
dwindle_tree_add(Monitor *m, Client *c)
{
    DwindleNode *leaf, *parent, *target;
    int x, y;

    if (!m || !c || c->isfloating)
        return;
    if (dwindle_tree_find(m->dwindle_root, c))
        return;

    leaf = dwindle_node_new(c);
    if (!leaf)
        return;

    if (!m->dwindle_root) {
        m->dwindle_root = leaf;
        return;
    }

    target = NULL;
    if (getrootptr(&x, &y))
        target = dwindle_tree_at(m->dwindle_root, x, y);

    if (!target) {
        Client *it;
        for (it = nexttiled(m->clients); it; it = nexttiled(it->next)) {
            if (it != c) {
                target = dwindle_tree_find(m->dwindle_root, it);
                if (target)
                    break;
            }
        }
    }

    if (!target) {
        free(leaf);
        return;
    }

    parent = dwindle_node_new(NULL);
    if (!parent) {
        free(leaf);
        return;
    }

    parent->parent = target->parent;
    parent->split = target->parent ? target->parent->split ^ 1 : 0;

    if (parent->parent) {
        if (parent->parent->first == target)
            parent->parent->first = parent;
        else
            parent->parent->second = parent;
    } else {
        m->dwindle_root = parent;
    }

    target->parent = parent;
    leaf->parent = parent;

    if (parent->split == 0) {
        parent->first = target;
        parent->second = leaf;
    } else {
        parent->first = leaf;
        parent->second = target;
    }
}

static void
dwindle_tree_remove(Monitor *m, Client *c)
{
    DwindleNode *leaf, *parent, *sibling, *grandparent;

    if (!m || !c)
        return;

    leaf = dwindle_tree_find(m->dwindle_root, c);
    if (!leaf)
        return;

    parent = leaf->parent;
    if (!parent) {
        free(leaf);
        m->dwindle_root = NULL;
        return;
    }

    sibling = parent->first == leaf ? parent->second : parent->first;
    grandparent = parent->parent;

    if (grandparent) {
        if (grandparent->first == parent)
            grandparent->first = sibling;
        else
            grandparent->second = sibling;
        sibling->parent = grandparent;
    } else {
        m->dwindle_root = sibling;
        sibling->parent = NULL;
    }

    free(leaf);
    free(parent);
}

static void
dwindle_tree_free_node(DwindleNode *node)
{
    if (!node)
        return;
    dwindle_tree_free_node(node->first);
    dwindle_tree_free_node(node->second);
    free(node);
}

static void
dwindle_tree_free(Monitor *m)
{
    if (!m)
        return;
    dwindle_tree_free_node(m->dwindle_root);
    m->dwindle_root = NULL;
}

#endif /* FIBONACCI_DWINDLE_LAYOUT */


#if FIBONACCI_DWINDLE_LAYOUT

static int
dwindle_tree_visible_count(DwindleNode *node)
{
    if (!node)
        return 0;
    if (node->client)
        return ISVISIBLE(node->client) && !node->client->isfloating;
    return dwindle_tree_visible_count(node->first)
        + dwindle_tree_visible_count(node->second);
}

static void
dwindle_tree_arrange_node(DwindleNode *node, int x, int y, int w, int h, int ih, int iv)
{
    int first, second, nfirst, nsecond, gap;

    if (!node || w < 1 || h < 1)
        return;

    if (node->client) {
        Client *c = node->client;
        if (ISVISIBLE(c) && !c->isfloating)
            resize(c, x, y, MAX(1, w - 2 * c->bw),
                MAX(1, h - 2 * c->bw), False);
        return;
    }

    nfirst = dwindle_tree_visible_count(node->first);
    nsecond = dwindle_tree_visible_count(node->second);

    if (!nfirst && !nsecond)
        return;
    if (!nfirst) {
        dwindle_tree_arrange_node(node->second, x, y, w, h, ih, iv);
        return;
    }
    if (!nsecond) {
        dwindle_tree_arrange_node(node->first, x, y, w, h, ih, iv);
        return;
    }

    if (node->split == 0) {
        gap = MIN(iv, MAX(0, w - 2));
        first = (w - gap) / 2;
        second = w - gap - first;
        dwindle_tree_arrange_node(node->first, x, y, first, h, ih, iv);
        dwindle_tree_arrange_node(node->second, x + first + gap, y, second, h, ih, iv);
    } else {
        gap = MIN(ih, MAX(0, h - 2));
        first = (h - gap) / 2;
        second = h - gap - first;
        dwindle_tree_arrange_node(node->first, x, y, w, first, ih, iv);
        dwindle_tree_arrange_node(node->second, x, y + first + gap, w, second, ih, iv);
    }
}

static void
dwindle_tree_arrange(Monitor *m)
{
    int oh = 0, ov = 0, ih = 0, iv = 0;
    unsigned int n = 0;

    if (!m || !m->dwindle_root)
        return;

#if VANITYGAPS_PATCH
    getgaps(m, &oh, &ov, &ih, &iv, &n);
#endif

    dwindle_tree_arrange_node(m->dwindle_root,
        m->wx + ov, m->wy + oh,
        MAX(1, m->ww - 2 * ov), MAX(1, m->wh - 2 * oh), ih, iv);
}

#endif /* FIBONACCI_DWINDLE_LAYOUT */
